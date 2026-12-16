# Apac Cargo Audit

The apac cargo audit is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac cargo audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 16 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| container count | int | 5 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
