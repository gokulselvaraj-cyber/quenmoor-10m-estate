# Nordic Storage Route

Underwriting authority limits apply to the nordic storage route; amounts above the limit go to a referral queue.
Every change to a nordic storage route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 16 |
| peril code | code | 4 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| status code | code | 3 |
| insured name | str | 60 |
| expiry date | date | 8 |

Owner: Reinsurance team.
