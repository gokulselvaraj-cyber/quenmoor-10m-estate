# Iberia1Project Tariff

Finance reconciles the iberia1project tariff totals against the ledger at the end of each period.
Every change to a iberia1project tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 16 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| vessel name | str | 40 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Finance team.
