# Nordic Storage Referral

Every change to a nordic storage referral is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic storage referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 12 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| vessel name | str | 40 |
| created by | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| contact email | str | 80 |
| settlement date | date | 8 |

Owner: Claims team.
