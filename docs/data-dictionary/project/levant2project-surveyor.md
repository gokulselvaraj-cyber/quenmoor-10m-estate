# Levant2Project Surveyor

Finance reconciles the levant2project surveyor totals against the ledger at the end of each period.
The levant2project surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 16 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| status code | code | 3 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| country code | code | 2 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Finance team.
