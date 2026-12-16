# Apac Marine Surveyor

The apac marine surveyor is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac marine surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| remarks | str | 120 |
| port of loading | str | 5 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| line count | int | 5 |

Owner: Reinsurance team.
