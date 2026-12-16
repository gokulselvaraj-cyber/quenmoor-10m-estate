# Nordic Inland Currency

The nordic inland currency is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic inland currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| inland ref | str | 12 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| currency code | code | 3 |
| country code | code | 2 |
| expiry date | date | 8 |

Owner: Underwriting team.
