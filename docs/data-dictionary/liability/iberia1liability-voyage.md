# Iberia1Liability Voyage

Every change to a iberia1liability voyage is written to the audit table with the user id and a timestamp.
The iberia1liability voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 12 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| peril code | code | 4 |

Owner: Underwriting team.
