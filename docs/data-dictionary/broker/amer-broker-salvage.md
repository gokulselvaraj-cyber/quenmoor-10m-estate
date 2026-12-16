# Amer Broker Salvage

The amer broker salvage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer broker salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 16 |
| created by | str | 12 |
| voyage ref | str | 16 |
| country code | code | 2 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Finance team.
