# Apac1Storage Endorsement

The nightly batch picks up open apac1storage endorsement records and carries them into the bordereau extract.
The apac1storage endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 12 |
| updated ts | ts | 26 |
| status code | code | 3 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| peril code | code | 4 |
| reserve amount | dec | 15 |

Owner: Operations team.
