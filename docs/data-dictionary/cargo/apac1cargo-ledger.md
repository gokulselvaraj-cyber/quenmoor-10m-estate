# Apac1Cargo Ledger

Finance reconciles the apac1cargo ledger totals against the ledger at the end of each period.
The nightly batch picks up open apac1cargo ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 16 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
