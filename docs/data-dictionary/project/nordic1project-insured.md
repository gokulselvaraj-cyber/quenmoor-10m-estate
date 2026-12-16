# Nordic1Project Insured

Underwriting authority limits apply to the nordic1project insured; amounts above the limit go to a referral queue.
Finance reconciles the nordic1project insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 16 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| quantity | int | 9 |
| country code | code | 2 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| created ts | ts | 26 |

Owner: Reinsurance team.
