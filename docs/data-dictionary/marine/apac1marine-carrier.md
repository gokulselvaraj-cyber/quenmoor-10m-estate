# Apac1Marine Carrier

The nightly batch picks up open apac1marine carrier records and carries them into the bordereau extract.
The apac1marine carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| marine ref | str | 12 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |

Owner: Finance team.
