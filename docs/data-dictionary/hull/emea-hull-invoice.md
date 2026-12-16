# Emea Hull Invoice

The emea hull invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea hull invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 12 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| container count | int | 5 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Operations team.
