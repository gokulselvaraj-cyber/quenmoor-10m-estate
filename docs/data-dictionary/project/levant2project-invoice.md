# Levant2Project Invoice

Finance reconciles the levant2project invoice totals against the ledger at the end of each period.
The levant2project invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 16 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
