# Gulf1Fleet Peril

The gulf1fleet peril is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1fleet peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 16 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| quantity | int | 9 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| line count | int | 5 |

Owner: Finance team.
