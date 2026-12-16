# Gulf Broker Coverage

The nightly batch picks up open gulf broker coverage records and carries them into the bordereau extract.
The gulf broker coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 16 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| created by | str | 12 |
| container count | int | 5 |

Owner: Finance team.
