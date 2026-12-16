# Apac1Hull Depot

Every change to a apac1hull depot is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1hull depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 16 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |

Owner: Claims team.
