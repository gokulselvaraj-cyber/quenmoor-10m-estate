# Levant2Hull Binder

The levant2hull binder is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2hull binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| hull ref | str | 12 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
