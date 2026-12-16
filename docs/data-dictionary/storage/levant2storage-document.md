# Levant2Storage Document

Finance reconciles the levant2storage document totals against the ledger at the end of each period.
Every change to a levant2storage document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 16 |
| tax amount | dec | 13 |
| status code | code | 3 |
| effective date | date | 8 |
| container count | int | 5 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| contact email | str | 80 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Operations team.
