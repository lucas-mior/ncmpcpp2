#if !defined(CURL_HANDLE_C)
#define CURL_HANDLE_C

#include "cbase.h"
#include "ncmpcpp2.h"

#include "c/ncm_c.h"
#include "curl_handle.h"

typedef struct NcmCurlResponseWriter {
    String *buffer;
} NcmCurlResponseWriter;

// Note: write_data is a callback used from curl lib,
// so we are forced to use stupid size_t
static size_t
write_data(char *buffer, size_t size, size_t nmemb, void *data) {
    NcmCurlResponseWriter *writer;
    size_t bytes;

    if ((size != 0) && (nmemb > SIZE_MAX/size)) {
        return 0;
    }

    bytes = size*nmemb;
    writer = data;

    ASSERT(writer != NULL);
    ASSERT(writer->buffer != NULL);

    if ((writer->buffer->len >= INT32_MAX)
        || (bytes > (size_t)(INT32_MAX - writer->buffer->len - 1))) {
        return 0;
    }

    if (bytes > 0) {
        STR_APPEND(writer->buffer, buffer, (int32)bytes);
    }

    return bytes;
}

int32
ncm_curl_perform(String *data,
                 char *url, int32 url_len,
                 char *referer, int32 referer_len,
                 bool follow_redirect,
                 int32 timeout_seconds) {
    CURLcode result;
    CURL *curl;
    String url_string = {0};
    String referer_string = {0};
    NcmCurlResponseWriter writer = {.buffer = data};

    str_clear(data);

    STR_APPEND(&url_string, url, url_len);
    STR_APPEND(&referer_string, referer, referer_len);

    if ((curl = curl_easy_init()) == NULL) {
        result = CURLE_FAILED_INIT;
        goto cleanup;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url_string.data);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &writer);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, (long)timeout_seconds);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, (long)timeout_seconds);
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(curl, CURLOPT_FAILONERROR, 1L);
    curl_easy_setopt(curl, CURLOPT_ACCEPT_ENCODING, "");
    curl_easy_setopt(curl, CURLOPT_USERAGENT,
                     "Mozilla/5.0 (compatible; ncmpcpp/" PACKAGE_VERSION ")");
    if (follow_redirect) {
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    }
    if (referer_string.len > 0) {
        curl_easy_setopt(curl, CURLOPT_REFERER, referer_string.data);
    }

    result = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

cleanup:
    writer.buffer = NULL;
    str_free(&referer_string);
    str_free(&url_string);

    switch ((int32)result) {
    case CURLE_OK:
        return 0;
    case CURLE_OUT_OF_MEMORY:
        return -ENOMEM;
    case CURLE_OPERATION_TIMEDOUT:
        return -ETIMEDOUT;
    case CURLE_URL_MALFORMAT:
    case CURLE_BAD_FUNCTION_ARGUMENT:
        return -EINVAL;
    default:
        return -NCM_ERROR_NETWORK;
    }
}

int32
ncm_curl_escape(String *out, char *string, int32 string_len) {
    char *escaped;

    str_clear(out);
    if ((escaped = curl_easy_escape(NULL, string, string_len)) == NULL) {
        return -ENOMEM;
    }

    for (int32 i = 0; escaped[i] != '\0'; i += 1) {
        str_append_byte(out, escaped[i]);
    }
    curl_free(escaped);
    return 0;
}

#endif /* CURL_HANDLE_C */
