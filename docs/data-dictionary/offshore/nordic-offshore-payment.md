# Nordic Offshore Payment

Finance reconciles the nordic offshore payment totals against the ledger at the end of each period.
Every change to a nordic offshore payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 16 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Finance team.
