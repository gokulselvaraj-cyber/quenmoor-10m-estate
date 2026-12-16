# Levant Hull Salvage

Finance reconciles the levant hull salvage totals against the ledger at the end of each period.
Every change to a levant hull salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| hull ref | str | 10 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| container count | int | 5 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Operations team.
