# Emea Liability Commission

The emea liability commission is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea liability commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| container count | int | 5 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Finance team.
