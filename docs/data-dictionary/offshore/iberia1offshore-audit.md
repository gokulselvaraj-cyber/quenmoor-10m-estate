# Iberia1Offshore Audit

Finance reconciles the iberia1offshore audit totals against the ledger at the end of each period.
The iberia1offshore audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 16 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| status code | code | 3 |
| insured name | str | 60 |
| line count | int | 5 |
| surveyor ref | str | 12 |

Owner: Finance team.
