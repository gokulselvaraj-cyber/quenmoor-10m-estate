# Gulf Broker Reconciliation

Finance reconciles the gulf broker reconciliation totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf broker reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 12 |
| effective date | date | 8 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| line count | int | 5 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Operations team.
