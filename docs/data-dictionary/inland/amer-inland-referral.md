# Amer Inland Referral

Finance reconciles the amer inland referral totals against the ledger at the end of each period.
Every change to a amer inland referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| insured name | str | 60 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| priority | int | 3 |
| rate pct | dec | 7 |

Owner: Finance team.
