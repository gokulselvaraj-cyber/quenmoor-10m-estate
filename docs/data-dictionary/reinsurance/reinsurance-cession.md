# Reinsurance Cession

The reinsurance cession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open reinsurance cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| reinsurance ref | str | 10 |
| country code | code | 2 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| status code | code | 3 |
| created ts | ts | 26 |
| line count | int | 5 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |

Owner: Finance team.
