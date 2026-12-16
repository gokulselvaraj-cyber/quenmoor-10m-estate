# Iberia1Inland Policy

Finance reconciles the iberia1inland policy totals against the ledger at the end of each period.
The iberia1inland policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 12 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| country code | code | 2 |
| cargo class | code | 4 |
| port of discharge | str | 5 |

Owner: Underwriting team.
