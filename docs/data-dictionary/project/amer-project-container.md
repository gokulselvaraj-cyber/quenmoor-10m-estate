# Amer Project Container

The amer project container is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer project container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 10 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |

Owner: Operations team.
