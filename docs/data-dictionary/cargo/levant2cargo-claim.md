# Levant2Cargo Claim

Underwriting authority limits apply to the levant2cargo claim; amounts above the limit go to a referral queue.
Finance reconciles the levant2cargo claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| cargo ref | str | 16 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| net amount | dec | 15 |
| country code | code | 2 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Operations team.
