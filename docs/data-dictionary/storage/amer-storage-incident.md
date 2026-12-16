# Amer Storage Incident

Finance reconciles the amer storage incident totals against the ledger at the end of each period.
Every change to a amer storage incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 16 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| insured name | str | 60 |
| priority | int | 3 |
| container count | int | 5 |
| broker ref | str | 14 |

Owner: Claims team.
