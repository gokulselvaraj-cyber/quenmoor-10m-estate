# Baltic1Liability Reconciliation

Underwriting authority limits apply to the baltic1liability reconciliation; amounts above the limit go to a referral queue.
Finance reconciles the baltic1liability reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 16 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| lien flag | bool | 1 |
| container count | int | 5 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| remarks | str | 120 |

Owner: Operations team.
