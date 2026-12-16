# Levant Inland Adjuster

Every change to a levant inland adjuster is written to the audit table with the user id and a timestamp.
Finance reconciles the levant inland adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 12 |
| settlement date | date | 8 |
| line count | int | 5 |
| priority | int | 3 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| gross amount | dec | 15 |

Owner: Operations team.
