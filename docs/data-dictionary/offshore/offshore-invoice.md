# Offshore Invoice

Every change to a offshore invoice is written to the audit table with the user id and a timestamp.
Finance reconciles the offshore invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |

Owner: Operations team.
