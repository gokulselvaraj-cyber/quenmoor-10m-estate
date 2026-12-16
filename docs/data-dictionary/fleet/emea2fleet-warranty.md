# Emea2Fleet Warranty

Finance reconciles the emea2fleet warranty totals against the ledger at the end of each period.
The emea2fleet warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 10 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| cargo class | code | 4 |
| container count | int | 5 |

Owner: Finance team.
