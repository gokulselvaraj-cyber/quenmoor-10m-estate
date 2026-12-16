# Emea Storage Tariff

The emea storage tariff is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea storage tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 10 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| port of loading | str | 5 |

Owner: Operations team.
