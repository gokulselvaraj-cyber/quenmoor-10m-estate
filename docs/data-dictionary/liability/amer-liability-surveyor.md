# Amer Liability Surveyor

The amer liability surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer liability surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 12 |
| remarks | str | 120 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| created by | str | 12 |
| line count | int | 5 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |

Owner: Claims team.
