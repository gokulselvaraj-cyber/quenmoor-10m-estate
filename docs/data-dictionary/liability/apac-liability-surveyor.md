# Apac Liability Surveyor

Finance reconciles the apac liability surveyor totals against the ledger at the end of each period.
The apac liability surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| peril code | code | 4 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |

Owner: Finance team.
