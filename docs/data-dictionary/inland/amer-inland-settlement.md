# Amer Inland Settlement

Finance reconciles the amer inland settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer inland settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| priority | int | 3 |

Owner: Finance team.
