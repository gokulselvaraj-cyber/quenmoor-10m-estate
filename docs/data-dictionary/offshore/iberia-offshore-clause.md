# Iberia Offshore Clause

The iberia offshore clause is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia offshore clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 10 |
| remarks | str | 120 |
| container count | int | 5 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| effective date | date | 8 |

Owner: Operations team.
