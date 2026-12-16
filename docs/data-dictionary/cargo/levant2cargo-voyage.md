# Levant2Cargo Voyage

Finance reconciles the levant2cargo voyage totals against the ledger at the end of each period.
Every change to a levant2cargo voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| container count | int | 5 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Claims team.
