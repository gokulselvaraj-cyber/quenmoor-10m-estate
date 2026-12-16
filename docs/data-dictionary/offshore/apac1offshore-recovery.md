# Apac1Offshore Recovery

Finance reconciles the apac1offshore recovery totals against the ledger at the end of each period.
The apac1offshore recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| offshore ref | str | 12 |
| status code | code | 3 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| remarks | str | 120 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
