# Amer1Offshore Journal

Finance reconciles the amer1offshore journal totals against the ledger at the end of each period.
Every change to a amer1offshore journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| offshore ref | str | 12 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| insured name | str | 60 |

Owner: Claims team.
