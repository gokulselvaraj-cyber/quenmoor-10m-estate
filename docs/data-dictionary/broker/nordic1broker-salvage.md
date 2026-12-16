# Nordic1Broker Salvage

Finance reconciles the nordic1broker salvage totals against the ledger at the end of each period.
The nordic1broker salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 16 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |

Owner: Operations team.
