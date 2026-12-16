# Gulf Project Reconciliation

Finance reconciles the gulf project reconciliation totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf project reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 16 |
| net amount | dec | 15 |
| country code | code | 2 |
| created by | str | 12 |
| priority | int | 3 |
| quantity | int | 9 |
| port of loading | str | 5 |
| line count | int | 5 |
| reserve amount | dec | 15 |

Owner: Claims team.
