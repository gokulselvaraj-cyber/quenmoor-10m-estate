# Amer1Reinsurance Ledger

Finance reconciles the amer1reinsurance ledger totals against the ledger at the end of each period.
Every change to a amer1reinsurance ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 10 |
| status code | code | 3 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| container count | int | 5 |
| vessel name | str | 40 |

Owner: Reinsurance team.
