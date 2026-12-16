# Iberia1Project Instalment

Finance reconciles the iberia1project instalment totals against the ledger at the end of each period.
Every change to a iberia1project instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 16 |
| settlement date | date | 8 |
| peril code | code | 4 |
| quantity | int | 9 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| remarks | str | 120 |

Owner: Finance team.
