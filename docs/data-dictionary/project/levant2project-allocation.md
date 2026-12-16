# Levant2Project Allocation

Underwriting authority limits apply to the levant2project allocation; amounts above the limit go to a referral queue.
Finance reconciles the levant2project allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 16 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| insured name | str | 60 |

Owner: Reinsurance team.
