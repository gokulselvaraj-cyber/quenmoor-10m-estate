# Levant2Broker Clause

Every change to a levant2broker clause is written to the audit table with the user id and a timestamp.
Every change to a levant2broker clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 10 |
| created ts | ts | 26 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Reinsurance team.
