# Emea1Liability Invoice

Finance reconciles the emea1liability invoice totals against the ledger at the end of each period.
The emea1liability invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 10 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| status code | code | 3 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |

Owner: Finance team.
