# Cargo Quote

The cargo quote is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the cargo quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 12 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| effective date | date | 8 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |

Owner: Finance team.
