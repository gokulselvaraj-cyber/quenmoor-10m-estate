# Offshore Document

The nightly batch picks up open offshore document records and carries them into the bordereau extract.
The offshore document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| offshore ref | str | 16 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| settlement date | date | 8 |

Owner: Underwriting team.
