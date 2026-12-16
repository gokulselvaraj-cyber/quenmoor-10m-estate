# Apac Offshore Allocation

The apac offshore allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac offshore allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 12 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| status code | code | 3 |
| currency code | code | 3 |

Owner: Finance team.
