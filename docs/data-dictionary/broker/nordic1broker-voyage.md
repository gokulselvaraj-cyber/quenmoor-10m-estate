# Nordic1Broker Voyage

Every change to a nordic1broker voyage is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1broker voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 10 |
| line count | int | 5 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| country code | code | 2 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| expiry date | date | 8 |

Owner: Operations team.
