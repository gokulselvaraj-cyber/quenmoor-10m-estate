# Amer Cargo Deductible

Finance reconciles the amer cargo deductible totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer cargo deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Claims team.
