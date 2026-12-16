# Nordic Project Ledger

Finance reconciles the nordic project ledger totals against the ledger at the end of each period.
Every change to a nordic project ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 10 |
| contact email | str | 80 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| port of loading | str | 5 |

Owner: Finance team.
