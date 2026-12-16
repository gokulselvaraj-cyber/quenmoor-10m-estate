# Levant2Inland Currency

The levant2inland currency is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2inland currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| inland ref | str | 10 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| effective date | date | 8 |

Owner: Claims team.
