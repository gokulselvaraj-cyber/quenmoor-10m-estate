# Baltic1Storage Document

Every change to a baltic1storage document is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1storage document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 16 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| remarks | str | 120 |
| quantity | int | 9 |
| expiry date | date | 8 |

Owner: Finance team.
