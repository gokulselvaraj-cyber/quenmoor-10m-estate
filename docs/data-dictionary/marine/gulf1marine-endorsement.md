# Gulf1Marine Endorsement

The gulf1marine endorsement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1marine endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 12 |
| tax amount | dec | 13 |
| status code | code | 3 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| line count | int | 5 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| insured name | str | 60 |
| created ts | ts | 26 |

Owner: Finance team.
