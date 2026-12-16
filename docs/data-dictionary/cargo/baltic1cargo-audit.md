# Baltic1Cargo Audit

The baltic1cargo audit is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1cargo audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 16 |
| net amount | dec | 15 |
| insured name | str | 60 |
| expiry date | date | 8 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Underwriting team.
