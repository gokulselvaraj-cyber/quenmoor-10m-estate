# Apac Fleet Adjuster

Every change to a apac fleet adjuster is written to the audit table with the user id and a timestamp.
The apac fleet adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| fleet ref | str | 10 |
| gross amount | dec | 15 |
| container count | int | 5 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| line count | int | 5 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |

Owner: Operations team.
