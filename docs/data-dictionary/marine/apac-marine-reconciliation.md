# Apac Marine Reconciliation

Finance reconciles the apac marine reconciliation totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac marine reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 12 |
| peril code | code | 4 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| created by | str | 12 |
| country code | code | 2 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |

Owner: Reinsurance team.
