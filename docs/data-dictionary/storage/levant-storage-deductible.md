# Levant Storage Deductible

Underwriting authority limits apply to the levant storage deductible; amounts above the limit go to a referral queue.
Finance reconciles the levant storage deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 10 |
| container count | int | 5 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| created by | str | 12 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| priority | int | 3 |

Owner: Operations team.
