# Gulf1Offshore Peril

Every change to a gulf1offshore peril is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1offshore peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| offshore ref | str | 10 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| currency code | code | 3 |
| container count | int | 5 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| settlement date | date | 8 |

Owner: Finance team.
