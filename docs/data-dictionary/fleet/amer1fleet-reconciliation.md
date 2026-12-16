# Amer1Fleet Reconciliation

Every change to a amer1fleet reconciliation is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1fleet reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 12 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| created by | str | 12 |

Owner: Operations team.
