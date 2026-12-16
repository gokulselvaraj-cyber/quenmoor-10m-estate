# Inland Excess

The inland excess is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the inland excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 12 |
| country code | code | 2 |
| remarks | str | 120 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| container count | int | 5 |
| effective date | date | 8 |
| contact email | str | 80 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |

Owner: Finance team.
