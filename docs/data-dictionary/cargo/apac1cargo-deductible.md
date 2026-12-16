# Apac1Cargo Deductible

Underwriting authority limits apply to the apac1cargo deductible; amounts above the limit go to a referral queue.
The apac1cargo deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| status code | code | 3 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| currency code | code | 3 |
| quantity | int | 9 |

Owner: Operations team.
