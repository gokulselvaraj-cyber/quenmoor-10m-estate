# Apac1Reinsurance Audit

Underwriting authority limits apply to the apac1reinsurance audit; amounts above the limit go to a referral queue.
The apac1reinsurance audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 10 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| quantity | int | 9 |

Owner: Reinsurance team.
