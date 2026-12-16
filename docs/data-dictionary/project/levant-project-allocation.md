# Levant Project Allocation

The levant project allocation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant project allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 10 |
| created ts | ts | 26 |
| country code | code | 2 |
| currency code | code | 3 |
| line count | int | 5 |
| created by | str | 12 |
| port of discharge | str | 5 |
| status code | code | 3 |
| port of loading | str | 5 |

Owner: Finance team.
