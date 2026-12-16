# Emea1Liability Reconciliation

Finance reconciles the emea1liability reconciliation totals against the ledger at the end of each period.
The nightly batch picks up open emea1liability reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 16 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| line count | int | 5 |
| expiry date | date | 8 |

Owner: Claims team.
