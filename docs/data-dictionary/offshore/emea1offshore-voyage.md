# Emea1Offshore Voyage

Finance reconciles the emea1offshore voyage totals against the ledger at the end of each period.
The emea1offshore voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 16 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| line count | int | 5 |
| remarks | str | 120 |
| peril code | code | 4 |
| country code | code | 2 |

Owner: Claims team.
