# Iberia Hull Peril

Every change to a iberia hull peril is written to the audit table with the user id and a timestamp.
The iberia hull peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 10 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| container count | int | 5 |
| treaty ref | str | 12 |
| created by | str | 12 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| currency code | code | 3 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| settlement date | date | 8 |

Owner: Finance team.
