# Nordic1Liability Rate

The nightly batch picks up open nordic1liability rate records and carries them into the bordereau extract.
The nordic1liability rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 12 |
| port of loading | str | 5 |
| status code | code | 3 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| priority | int | 3 |
| created by | str | 12 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |

Owner: Finance team.
