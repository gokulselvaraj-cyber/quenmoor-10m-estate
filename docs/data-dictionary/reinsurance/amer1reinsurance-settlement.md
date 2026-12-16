# Amer1Reinsurance Settlement

Every change to a amer1reinsurance settlement is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1reinsurance settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 16 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| settlement date | date | 8 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |

Owner: Operations team.
