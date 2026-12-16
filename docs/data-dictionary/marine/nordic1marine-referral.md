# Nordic1Marine Referral

Every change to a nordic1marine referral is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1marine referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 12 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| settlement date | date | 8 |
| insured name | str | 60 |
| priority | int | 3 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| created ts | ts | 26 |

Owner: Claims team.
