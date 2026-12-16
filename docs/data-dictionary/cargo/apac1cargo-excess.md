# Apac1Cargo Excess

The nightly batch picks up open apac1cargo excess records and carries them into the bordereau extract.
Finance reconciles the apac1cargo excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 12 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| line count | int | 5 |
| quantity | int | 9 |

Owner: Claims team.
