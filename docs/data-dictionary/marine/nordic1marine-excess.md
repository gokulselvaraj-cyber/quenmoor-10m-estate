# Nordic1Marine Excess

Finance reconciles the nordic1marine excess totals against the ledger at the end of each period.
Every change to a nordic1marine excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 16 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| created by | str | 12 |
| currency code | code | 3 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| net amount | dec | 15 |

Owner: Operations team.
