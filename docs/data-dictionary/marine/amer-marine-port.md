# Amer Marine Port

Finance reconciles the amer marine port totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer marine port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 16 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| container count | int | 5 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| created by | str | 12 |
| broker ref | str | 14 |

Owner: Operations team.
