# Iberia Reinsurance Ledger

Every change to a iberia reinsurance ledger is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia reinsurance ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 10 |
| country code | code | 2 |
| created ts | ts | 26 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| peril code | code | 4 |

Owner: Finance team.
