# Baltic Storage Surveyor

Underwriting authority limits apply to the baltic storage surveyor; amounts above the limit go to a referral queue.
Finance reconciles the baltic storage surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 16 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| created ts | ts | 26 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| container count | int | 5 |
| cargo class | code | 4 |
| insured name | str | 60 |
| port of loading | str | 5 |
| vessel name | str | 40 |

Owner: Finance team.
