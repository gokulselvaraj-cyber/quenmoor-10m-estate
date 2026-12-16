# Apac Transit Surveyor

Finance reconciles the apac transit surveyor totals against the ledger at the end of each period.
The apac transit surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 10 |
| line count | int | 5 |
| broker ref | str | 14 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| created by | str | 12 |
| cancelled flag | bool | 1 |

Owner: Claims team.
