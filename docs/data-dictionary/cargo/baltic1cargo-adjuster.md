# Baltic1Cargo Adjuster

Every change to a baltic1cargo adjuster is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1cargo adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 10 |
| insured name | str | 60 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| created by | str | 12 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
