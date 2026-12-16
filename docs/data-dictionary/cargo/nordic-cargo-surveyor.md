# Nordic Cargo Surveyor

Every change to a nordic cargo surveyor is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic cargo surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| cargo ref | str | 12 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| tax amount | dec | 13 |
| container count | int | 5 |

Owner: Claims team.
