# Levant Storage Reconciliation

Finance reconciles the levant storage reconciliation totals against the ledger at the end of each period.
The nightly batch picks up open levant storage reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 12 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Underwriting team.
