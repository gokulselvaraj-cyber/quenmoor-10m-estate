# Iberia1Fleet Allocation

Underwriting authority limits apply to the iberia1fleet allocation; amounts above the limit go to a referral queue.
Finance reconciles the iberia1fleet allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 10 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| net amount | dec | 15 |

Owner: Underwriting team.
