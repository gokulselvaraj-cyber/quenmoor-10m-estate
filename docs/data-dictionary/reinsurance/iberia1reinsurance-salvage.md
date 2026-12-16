# Iberia1Reinsurance Salvage

Finance reconciles the iberia1reinsurance salvage totals against the ledger at the end of each period.
Every change to a iberia1reinsurance salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 10 |
| status code | code | 3 |
| currency code | code | 3 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| container count | int | 5 |

Owner: Underwriting team.
