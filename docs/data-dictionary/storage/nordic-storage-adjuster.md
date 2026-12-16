# Nordic Storage Adjuster

Every change to a nordic storage adjuster is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic storage adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| storage ref | str | 10 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| status code | code | 3 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Operations team.
