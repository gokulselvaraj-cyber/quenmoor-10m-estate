# Nordic Marine Commission

Underwriting authority limits apply to the nordic marine commission; amounts above the limit go to a referral queue.
Every change to a nordic marine commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| marine ref | str | 16 |
| line count | int | 5 |
| created by | str | 12 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| peril code | code | 4 |
| country code | code | 2 |

Owner: Claims team.
