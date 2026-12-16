# Amer1Inland Ledger

Finance reconciles the amer1inland ledger totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1inland ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 16 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| status code | code | 3 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| vessel name | str | 40 |

Owner: Operations team.
