# Nordic Marine Certificate

Underwriting authority limits apply to the nordic marine certificate; amounts above the limit go to a referral queue.
Every change to a nordic marine certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| marine ref | str | 12 |
| quantity | int | 9 |
| created by | str | 12 |
| country code | code | 2 |
| voyage ref | str | 16 |
| line count | int | 5 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| status code | code | 3 |
| expiry date | date | 8 |
| contact email | str | 80 |
| net amount | dec | 15 |

Owner: Claims team.
