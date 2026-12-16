# Baltic1Offshore Currency

The nightly batch picks up open baltic1offshore currency records and carries them into the bordereau extract.
The baltic1offshore currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| offshore ref | str | 16 |
| vessel name | str | 40 |
| status code | code | 3 |
| peril code | code | 4 |
| priority | int | 3 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| settlement date | date | 8 |

Owner: Finance team.
