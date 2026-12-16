# Nordic Offshore Settlement

Every change to a nordic offshore settlement is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic offshore settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 10 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| status code | code | 3 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |

Owner: Claims team.
