# Apac Liability Recovery

The nightly batch picks up open apac liability recovery records and carries them into the bordereau extract.
The apac liability recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 10 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| peril code | code | 4 |
| created ts | ts | 26 |
| contact email | str | 80 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| insured name | str | 60 |
| remarks | str | 120 |
| treaty ref | str | 12 |

Owner: Finance team.
