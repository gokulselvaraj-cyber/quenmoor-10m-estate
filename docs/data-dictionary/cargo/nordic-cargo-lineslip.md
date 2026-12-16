# Nordic Cargo Lineslip

Finance reconciles the nordic cargo lineslip totals against the ledger at the end of each period.
Every change to a nordic cargo lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Operations team.
