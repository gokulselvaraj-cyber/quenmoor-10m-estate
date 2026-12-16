# Emea2Storage Reconciliation

Finance reconciles the emea2storage reconciliation totals against the ledger at the end of each period.
Every change to a emea2storage reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 12 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| container count | int | 5 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| created by | str | 12 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| insured name | str | 60 |
| country code | code | 2 |
| expiry date | date | 8 |

Owner: Finance team.
