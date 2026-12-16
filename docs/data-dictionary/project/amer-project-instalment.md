# Amer Project Instalment

The amer project instalment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer project instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 12 |
| rate pct | dec | 7 |
| priority | int | 3 |
| net amount | dec | 15 |
| container count | int | 5 |
| currency code | code | 3 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |

Owner: Underwriting team.
