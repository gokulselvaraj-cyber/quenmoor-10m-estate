# Iberia1Marine Salvage

Finance reconciles the iberia1marine salvage totals against the ledger at the end of each period.
The iberia1marine salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 12 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| port of loading | str | 5 |
| created by | str | 12 |
| surveyor ref | str | 12 |

Owner: Operations team.
