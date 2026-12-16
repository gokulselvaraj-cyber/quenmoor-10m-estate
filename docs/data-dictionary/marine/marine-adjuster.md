# Marine Adjuster

Finance reconciles the marine adjuster totals against the ledger at the end of each period.
Every change to a marine adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 16 |
| container count | int | 5 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| priority | int | 3 |

Owner: Claims team.
