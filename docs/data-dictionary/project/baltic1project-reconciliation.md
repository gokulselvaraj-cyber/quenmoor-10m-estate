# Baltic1Project Reconciliation

Underwriting authority limits apply to the baltic1project reconciliation; amounts above the limit go to a referral queue.
Finance reconciles the baltic1project reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 12 |
| peril code | code | 4 |
| effective date | date | 8 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| quantity | int | 9 |
| updated ts | ts | 26 |

Owner: Operations team.
