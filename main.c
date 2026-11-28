#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// nov 26 2026 - figuring out how to retireve an email from a local server and display it in the terminal

#define FROM_ADDR "dhruv@test.com"
#define TO_ADDR "test@test.com"

static const char email_text[] = 
	"test email 2\n";

struct upload_status {
	size_t bytes_read;
};

static size_t cb(char *d, size_t size, size_t nmemb, void *p) {
	struct upload_status *upload_stat = (struct upload_status *)p;
	const char *data;
	size_t bytes = size * nmemb;
	size_t len;

	if ((size == 0) || (nmemb == 0) || ((size * nmemb) < 1)) {
		return 0;
	}

	data = &email_text[upload_stat->bytes_read];
	len = strlen(data);
	
	if (bytes < len) {
		len = bytes;
	}
	memcpy(d, data, len);
	upload_stat->bytes_read += len;

	return len;
}

int main() {
	CURL *curl;
	curl = curl_easy_init();
	CURLcode result;
	int smtp_status_code = -1;

	if (curl) {
		result = curl_global_init(CURL_GLOBAL_ALL);
		if (result != CURLE_OK) {
			return (int)result;
		}
		
		struct curl_slist *recipients = NULL;
		struct upload_status upload_stat = { 0 };

		curl_easy_setopt(curl, CURLOPT_URL, "smtp://127.0.0.1:3025");
		curl_easy_setopt(curl, CURLOPT_MAIL_FROM, FROM_ADDR);
		recipients = curl_slist_append(recipients, TO_ADDR);
		curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

		curl_easy_setopt(curl, CURLOPT_READFUNCTION, cb);
		curl_easy_setopt(curl, CURLOPT_READDATA, &upload_stat);
		curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);

		result = curl_easy_perform(curl);
		if (result != CURLE_OK) {
			fprintf(stderr, "curl_easy_perform() failed with %s\n", curl_easy_strerror(result));
		}

		curl_slist_free_all(recipients);
		curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &smtp_status_code);

		curl_easy_cleanup(curl);
	}

	curl_global_cleanup();
	
	printf("smtp response: %d\n", smtp_status_code);
	return (int)result;
}
