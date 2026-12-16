# Levant Offshore Payment

The levant offshore payment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant offshore payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 16 |
| port of loading | str | 5 |
| currency code | code | 3 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| insured name | str | 60 |
| surveyor ref | str | 12 |

Owner: Operations team.
