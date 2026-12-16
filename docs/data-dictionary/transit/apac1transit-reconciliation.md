# Apac1Transit Reconciliation

The nightly batch picks up open apac1transit reconciliation records and carries them into the bordereau extract.
Finance reconciles the apac1transit reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 16 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| country code | code | 2 |
| line count | int | 5 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| peril code | code | 4 |

Owner: Finance team.
