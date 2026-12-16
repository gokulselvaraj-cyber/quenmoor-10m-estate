# Storage Ledger

Every change to a storage ledger is written to the audit table with the user id and a timestamp.
Every change to a storage ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 16 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| port of loading | str | 5 |

Owner: Claims team.
