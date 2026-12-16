# Levant2Broker Cancellation

The levant2broker cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The levant2broker cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 10 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| status code | code | 3 |
| insured name | str | 60 |
| settlement date | date | 8 |
| quantity | int | 9 |
| currency code | code | 3 |
| container count | int | 5 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |

Owner: Operations team.
