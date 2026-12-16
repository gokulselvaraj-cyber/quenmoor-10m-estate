# Gulf Inland Statement

Finance reconciles the gulf inland statement totals against the ledger at the end of each period.
The gulf inland statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 16 |
| contact email | str | 80 |
| quantity | int | 9 |
| insured name | str | 60 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| line count | int | 5 |

Owner: Claims team.
