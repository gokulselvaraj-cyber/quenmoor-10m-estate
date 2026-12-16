# Iberia Hull Bordereau

The iberia hull bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia hull bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 12 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| container count | int | 5 |
| created ts | ts | 26 |
| currency code | code | 3 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| country code | code | 2 |
| approved flag | bool | 1 |
| peril code | code | 4 |

Owner: Claims team.
