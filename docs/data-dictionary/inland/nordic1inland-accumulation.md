# Nordic1Inland Accumulation

Finance reconciles the nordic1inland accumulation totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1inland accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| peril code | code | 4 |

Owner: Underwriting team.
