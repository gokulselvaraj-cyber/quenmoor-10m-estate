# Iberia1Cargo Reconciliation

Finance reconciles the iberia1cargo reconciliation totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1cargo reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 12 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
