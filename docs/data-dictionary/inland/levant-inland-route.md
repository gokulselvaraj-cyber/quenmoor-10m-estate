# Levant Inland Route

The levant inland route is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant inland route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 10 |
| peril code | code | 4 |
| line count | int | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| quantity | int | 9 |

Owner: Finance team.
