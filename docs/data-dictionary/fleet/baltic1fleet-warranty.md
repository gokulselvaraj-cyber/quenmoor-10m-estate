# Baltic1Fleet Warranty

Every change to a baltic1fleet warranty is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1fleet warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 16 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| rate pct | dec | 7 |

Owner: Finance team.
