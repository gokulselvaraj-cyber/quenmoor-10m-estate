# Iberia Hull Adjuster

The iberia hull adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia hull adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| hull ref | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| vessel name | str | 40 |

Owner: Underwriting team.
