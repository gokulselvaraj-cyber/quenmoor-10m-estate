# Emea Hull Adjuster

The emea hull adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea hull adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| hull ref | str | 12 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| container count | int | 5 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| priority | int | 3 |

Owner: Claims team.
