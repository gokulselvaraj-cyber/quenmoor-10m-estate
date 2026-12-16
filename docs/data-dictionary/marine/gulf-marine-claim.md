# Gulf Marine Claim

Finance reconciles the gulf marine claim totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf marine claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 16 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| line count | int | 5 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Finance team.
