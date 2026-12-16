# Amer1Liability Renewal

The amer1liability renewal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1liability renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 12 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| quantity | int | 9 |
| settlement date | date | 8 |
| container count | int | 5 |
| created by | str | 12 |
| line count | int | 5 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |

Owner: Operations team.
