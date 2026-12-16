# Apac Cargo Reserve

Underwriting authority limits apply to the apac cargo reserve; amounts above the limit go to a referral queue.
Finance reconciles the apac cargo reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 16 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
