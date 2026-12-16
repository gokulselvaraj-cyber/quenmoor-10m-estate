# Levant Marine Hold

Finance reconciles the levant marine hold totals against the ledger at the end of each period.
Every change to a levant marine hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| remarks | str | 120 |
| line count | int | 5 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| vessel name | str | 40 |

Owner: Finance team.
