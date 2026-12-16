# Nordic Broker Reconciliation

The nightly batch picks up open nordic broker reconciliation records and carries them into the bordereau extract.
Finance reconciles the nordic broker reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 12 |
| expiry date | date | 8 |
| line count | int | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| country code | code | 2 |
| contact email | str | 80 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
