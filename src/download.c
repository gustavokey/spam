#ifndef DOWNLOAD_C_INCLUDED
#define DOWNLOAD_C_INCLUDED

i32 https_download(i8 *url, i8 *path)
{
  SPAMLOG("spam", "https_download(\"%s\", \"%s\")", url, path);

  i32 rc = 0;
  FILE *f = NULL;
  CURL *handle = NULL;

  f = fopen(path, "w");

  if (f == NULL)
    return -1;

  handle = curl_easy_init();
  if (handle == NULL)
  {
    SPAMLOG("libCURL", "curl_easy_init() = NULL");
    return -2;
  }
  SPAMLOG("libCURL", "curl_easy_init() = (void *)%p", handle);

  rc = curl_easy_setopt(handle, CURLOPT_URL, url);
  if (rc != CURLE_OK) 
  {
    SPAMERROR("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_URL, \"%s\") = %d", handle, url, rc);
    return rc;
  }
  SPAMLOG("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_URL, \"%s\") = %d", handle, url, rc);

  rc = curl_easy_setopt(handle, CURLOPT_WRITEDATA, f);
  if (rc != CURLE_OK)
  {
    SPAMERROR("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_WRITEDATA, (void *)%p) = %d", handle, f, rc);
    return rc;
  }
  SPAMLOG("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_WRITEDATA, f) = %d", handle, rc);

  rc = curl_easy_perform(handle);
  if (rc != CURLE_OK) 
  {
    SPAMERROR("libCURL", "curl_easy_perform((void *)%p) = %d", handle, rc);
    return rc;
  }
  SPAMLOG("libCURL", "curl_easy_perform((void *)%p) = %d", handle, rc);

  fclose(f);

  SPAMLOG("spam", "Finished.");

  return 0;
}

#endif // DOWNLOAD_C_INCLUDED
