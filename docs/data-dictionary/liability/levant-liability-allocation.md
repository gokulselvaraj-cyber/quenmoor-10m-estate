# Levant Liability Allocation

Every change to a levant liability allocation is written to the audit table with the user id and a timestamp.
Finance reconciles the levant liability allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| country code | code | 2 |
| voyage ref | str | 16 |
| port of loading | str | 5 |

Owner: Operations team.
