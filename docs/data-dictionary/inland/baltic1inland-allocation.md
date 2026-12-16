# Baltic1Inland Allocation

Every change to a baltic1inland allocation is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1inland allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 10 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| broker ref | str | 14 |

Owner: Operations team.
