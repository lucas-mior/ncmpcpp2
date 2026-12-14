#if !defined(LASTFM_SERVICE_H)
#define LASTFM_SERVICE_H

#include "cbase.h"
#include "ncmpcpp2.h"

#include <curl/curl.h>

#include "c/ncm_c.h"

enum NcmLastfmServiceType {
    NCM_LASTFM_SERVICE_NONE,
    NCM_LASTFM_SERVICE_ARTIST_INFO,
};

typedef struct NcmLastfmResult {
    char *text;
    int32 text_len;
    bool success;
} NcmLastfmResult;

typedef int32 NcmLastfmCurlPerformFn(String *data,
                                     char *url, int32 url_len,
                                     char *referer, int32 referer_len,
                                     bool follow_redirect,
                                     int32 timeout_seconds, void *user);

typedef int32 NcmLastfmCurlEscapeFn(String *out,
                                    char *string, int32 string_len,
                                    void *user);

typedef struct NcmLastfmService {
    char *artist;
    char *lang;

    int32 artist_len;
    int32 lang_len;

    enum NcmLastfmServiceType type;
} NcmLastfmService;

void ncm_lastfm_result_destroy(NcmLastfmResult *);
void ncm_lastfm_result_clear(NcmLastfmResult *);
int32 ncm_lastfm_result_set(NcmLastfmResult *, bool, char *, int32);

void ncm_lastfm_service_destroy(NcmLastfmService *);
int32 ncm_lastfm_artist_info_init(NcmLastfmService *,
                                  char *artist, int32 artist_len,
                                  char *lang, int32 lang_len);
bool ncm_lastfm_service_is_equal(NcmLastfmService *left,
                                 NcmLastfmService *right);
char *ncm_lastfm_service_name(NcmLastfmService *);
enum NcmLastfmServiceType ncm_lastfm_service_type(NcmLastfmService *);
int32 ncm_lastfm_service_fetch(NcmLastfmService *, NcmLastfmResult *);

#endif /* LASTFM_SERVICE_H */
