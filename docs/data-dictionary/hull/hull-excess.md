# Hull Excess

Finance reconciles the hull excess totals against the ledger at the end of each period.
Underwriting authority limits apply to the hull excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 10 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| priority | int | 3 |
| updated ts | ts | 26 |
| quantity | int | 9 |

Owner: Finance team.
