# Amer Project Manifest

Finance reconciles the amer project manifest totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer project manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 16 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| container count | int | 5 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| contact email | str | 80 |
| created by | str | 12 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| effective date | date | 8 |

Owner: Operations team.
