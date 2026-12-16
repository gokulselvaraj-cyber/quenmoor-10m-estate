# Apac Cargo Reconciliation

The nightly batch picks up open apac cargo reconciliation records and carries them into the bordereau extract.
Finance reconciles the apac cargo reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 12 |
| rate pct | dec | 7 |
| country code | code | 2 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| container count | int | 5 |
| sum insured | dec | 15 |
| vessel name | str | 40 |

Owner: Operations team.
