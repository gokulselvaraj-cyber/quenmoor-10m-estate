# Iberia Transit Carrier

The iberia transit carrier is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia transit carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 16 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| peril code | code | 4 |

Owner: Finance team.
