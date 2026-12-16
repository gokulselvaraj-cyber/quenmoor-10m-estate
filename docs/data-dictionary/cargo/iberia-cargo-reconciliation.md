# Iberia Cargo Reconciliation

Underwriting authority limits apply to the iberia cargo reconciliation; amounts above the limit go to a referral queue.
Finance reconciles the iberia cargo reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 12 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| line count | int | 5 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
