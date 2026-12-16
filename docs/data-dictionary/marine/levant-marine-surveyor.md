# Levant Marine Surveyor

Finance reconciles the levant marine surveyor totals against the ledger at the end of each period.
Every change to a levant marine surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 16 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |

Owner: Finance team.
