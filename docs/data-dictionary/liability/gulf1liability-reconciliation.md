# Gulf1Liability Reconciliation

Finance reconciles the gulf1liability reconciliation totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1liability reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 10 |
| quantity | int | 9 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| container count | int | 5 |
| currency code | code | 3 |
| vessel name | str | 40 |
| rate pct | dec | 7 |

Owner: Claims team.
