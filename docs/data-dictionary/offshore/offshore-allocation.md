# Offshore Allocation

The offshore allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the offshore allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 12 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| status code | code | 3 |

Owner: Finance team.
