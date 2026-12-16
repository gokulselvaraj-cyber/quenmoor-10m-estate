# Amer1Transit Premium

Finance reconciles the amer1transit premium totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1transit premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 12 |
| contact email | str | 80 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| treaty ref | str | 12 |
| status code | code | 3 |
| settlement date | date | 8 |
| created ts | ts | 26 |

Owner: Claims team.
