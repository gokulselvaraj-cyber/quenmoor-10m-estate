# Nordic Liability Commission

The nightly batch picks up open nordic liability commission records and carries them into the bordereau extract.
The nordic liability commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 12 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| peril code | code | 4 |
| line count | int | 5 |
| created by | str | 12 |
| vessel name | str | 40 |
| updated ts | ts | 26 |

Owner: Underwriting team.
