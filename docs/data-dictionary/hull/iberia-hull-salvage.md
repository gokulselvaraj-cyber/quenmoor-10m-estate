# Iberia Hull Salvage

Every change to a iberia hull salvage is written to the audit table with the user id and a timestamp.
The iberia hull salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| hull ref | str | 10 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| container count | int | 5 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Operations team.
