# Iberia1Cargo Reserve

Finance reconciles the iberia1cargo reserve totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1cargo reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 10 |
| container count | int | 5 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| insured name | str | 60 |
| remarks | str | 120 |
| created ts | ts | 26 |
| effective date | date | 8 |

Owner: Underwriting team.
