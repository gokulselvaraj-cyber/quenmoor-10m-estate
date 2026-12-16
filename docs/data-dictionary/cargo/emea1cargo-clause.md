# Emea1Cargo Clause

Finance reconciles the emea1cargo clause totals against the ledger at the end of each period.
Every change to a emea1cargo clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 12 |
| country code | code | 2 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| voyage ref | str | 16 |

Owner: Claims team.
