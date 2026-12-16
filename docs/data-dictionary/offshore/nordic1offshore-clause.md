# Nordic1Offshore Clause

Every change to a nordic1offshore clause is written to the audit table with the user id and a timestamp.
Every change to a nordic1offshore clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 12 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| country code | code | 2 |
| contact email | str | 80 |
| tax amount | dec | 13 |

Owner: Claims team.
