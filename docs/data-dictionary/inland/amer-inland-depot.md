# Amer Inland Depot

Finance reconciles the amer inland depot totals against the ledger at the end of each period.
Every change to a amer inland depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 10 |
| container count | int | 5 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| contact email | str | 80 |
| settlement date | date | 8 |
| port of loading | str | 5 |

Owner: Finance team.
