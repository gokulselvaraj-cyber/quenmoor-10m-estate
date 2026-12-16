# Amer Inland Manifest

Underwriting authority limits apply to the amer inland manifest; amounts above the limit go to a referral queue.
Finance reconciles the amer inland manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 10 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| country code | code | 2 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| effective date | date | 8 |

Owner: Underwriting team.
