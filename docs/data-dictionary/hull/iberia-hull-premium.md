# Iberia Hull Premium

Finance reconciles the iberia hull premium totals against the ledger at the end of each period.
The iberia hull premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 12 |
| remarks | str | 120 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |

Owner: Finance team.
