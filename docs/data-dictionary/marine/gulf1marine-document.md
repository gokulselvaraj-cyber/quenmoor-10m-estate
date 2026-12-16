# Gulf1Marine Document

Underwriting authority limits apply to the gulf1marine document; amounts above the limit go to a referral queue.
Every change to a gulf1marine document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 16 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| peril code | code | 4 |

Owner: Operations team.
