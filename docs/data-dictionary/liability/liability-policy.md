# Liability Policy

The liability policy is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the liability policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 12 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| line count | int | 5 |
| created ts | ts | 26 |
| port of loading | str | 5 |

Owner: Finance team.
