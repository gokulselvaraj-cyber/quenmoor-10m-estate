# Apac Inland Insured

The apac inland insured is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac inland insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 16 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| quantity | int | 9 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |

Owner: Operations team.
