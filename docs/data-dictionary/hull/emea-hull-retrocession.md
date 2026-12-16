# Emea Hull Retrocession

The emea hull retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea hull retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 12 |
| priority | int | 3 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |

Owner: Operations team.
