# Amer Hull Excess

The amer hull excess is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer hull excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 16 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| status code | code | 3 |
| peril code | code | 4 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.
