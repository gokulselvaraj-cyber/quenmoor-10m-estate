# Apac1Offshore Policy

Every change to a apac1offshore policy is written to the audit table with the user id and a timestamp.
The apac1offshore policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 16 |
| container count | int | 5 |
| voyage ref | str | 16 |
| status code | code | 3 |
| currency code | code | 3 |
| quantity | int | 9 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
