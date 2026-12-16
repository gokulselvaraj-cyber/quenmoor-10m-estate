# Nordic1Hull Reconciliation

Finance reconciles the nordic1hull reconciliation totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1hull reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 16 |
| created ts | ts | 26 |
| container count | int | 5 |
| rate pct | dec | 7 |
| line count | int | 5 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.
