# Nordic Project Warranty

Finance reconciles the nordic project warranty totals against the ledger at the end of each period.
Every change to a nordic project warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 16 |
| created ts | ts | 26 |
| container count | int | 5 |
| updated ts | ts | 26 |
| status code | code | 3 |
| priority | int | 3 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| created by | str | 12 |
| insured name | str | 60 |
| country code | code | 2 |

Owner: Finance team.
