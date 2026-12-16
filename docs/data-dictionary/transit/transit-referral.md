# Transit Referral

Every change to a transit referral is written to the audit table with the user id and a timestamp.
Finance reconciles the transit referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 16 |
| broker ref | str | 14 |
| insured name | str | 60 |
| line count | int | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| priority | int | 3 |
| country code | code | 2 |

Owner: Operations team.
