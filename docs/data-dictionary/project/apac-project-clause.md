# Apac Project Clause

Every change to a apac project clause is written to the audit table with the user id and a timestamp.
Finance reconciles the apac project clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 16 |
| created by | str | 12 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
