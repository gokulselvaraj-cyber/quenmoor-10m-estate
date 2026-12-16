# Apac1Marine Claim

Finance reconciles the apac1marine claim totals against the ledger at the end of each period.
The apac1marine claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 12 |
| country code | code | 2 |
| line count | int | 5 |
| status code | code | 3 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| created by | str | 12 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Finance team.
