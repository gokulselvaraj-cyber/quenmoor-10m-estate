# Levant2Cargo Container

The levant2cargo container is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2cargo container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 10 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Claims team.
