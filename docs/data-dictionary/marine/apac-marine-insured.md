# Apac Marine Insured

The nightly batch picks up open apac marine insured records and carries them into the bordereau extract.
The apac marine insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 16 |
| vessel name | str | 40 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| currency code | code | 3 |
| line count | int | 5 |

Owner: Finance team.
