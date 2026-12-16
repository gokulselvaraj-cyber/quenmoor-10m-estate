# Emea1Marine Statement

Finance reconciles the emea1marine statement totals against the ledger at the end of each period.
Every change to a emea1marine statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 12 |
| rate pct | dec | 7 |
| created by | str | 12 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Operations team.
