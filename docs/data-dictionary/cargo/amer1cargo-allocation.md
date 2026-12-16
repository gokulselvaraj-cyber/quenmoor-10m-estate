# Amer1Cargo Allocation

Finance reconciles the amer1cargo allocation totals against the ledger at the end of each period.
Every change to a amer1cargo allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 10 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| currency code | code | 3 |
| quantity | int | 9 |
| port of loading | str | 5 |
| contact email | str | 80 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Operations team.
