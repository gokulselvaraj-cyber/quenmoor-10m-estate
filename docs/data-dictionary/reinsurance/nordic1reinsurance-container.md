# Nordic1Reinsurance Container

The nordic1reinsurance container is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1reinsurance container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 10 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| vessel name | str | 40 |
| status code | code | 3 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |

Owner: Finance team.
