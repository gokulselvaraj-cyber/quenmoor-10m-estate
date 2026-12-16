# Gulf Storage Quote

Finance reconciles the gulf storage quote totals against the ledger at the end of each period.
Every change to a gulf storage quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 16 |
| created by | str | 12 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| cargo class | code | 4 |
| remarks | str | 120 |
| container count | int | 5 |
| vessel name | str | 40 |
| sum insured | dec | 15 |

Owner: Claims team.
