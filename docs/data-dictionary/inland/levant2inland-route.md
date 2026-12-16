# Levant2Inland Route

Finance reconciles the levant2inland route totals against the ledger at the end of each period.
The levant2inland route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| contact email | str | 80 |
| status code | code | 3 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |

Owner: Claims team.
