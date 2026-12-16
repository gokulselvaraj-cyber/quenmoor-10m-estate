# Apac Fleet Quote

The apac fleet quote is created when the broker binds cover and is closed once the final settlement is posted.
The apac fleet quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| fleet ref | str | 16 |
| status code | code | 3 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| priority | int | 3 |
| quantity | int | 9 |
| country code | code | 2 |
| insured name | str | 60 |

Owner: Claims team.
