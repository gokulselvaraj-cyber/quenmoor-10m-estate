# Iberia1Broker Renewal

The nightly batch picks up open iberia1broker renewal records and carries them into the bordereau extract.
The iberia1broker renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 16 |
| status code | code | 3 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| country code | code | 2 |
| cargo class | code | 4 |
| expiry date | date | 8 |

Owner: Finance team.
