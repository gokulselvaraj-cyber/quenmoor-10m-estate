# Baltic1Fleet Coverage

The nightly batch picks up open baltic1fleet coverage records and carries them into the bordereau extract.
The baltic1fleet coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 10 |
| country code | code | 2 |
| created by | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| line count | int | 5 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| peril code | code | 4 |
| insured name | str | 60 |
| updated ts | ts | 26 |

Owner: Underwriting team.
