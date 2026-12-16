# Iberia Inland Salvage

The iberia inland salvage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia inland salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 12 |
| created ts | ts | 26 |
| container count | int | 5 |
| expiry date | date | 8 |
| status code | code | 3 |
| currency code | code | 3 |
| effective date | date | 8 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| settlement date | date | 8 |

Owner: Claims team.
