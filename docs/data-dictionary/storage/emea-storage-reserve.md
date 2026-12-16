# Emea Storage Reserve

Finance reconciles the emea storage reserve totals against the ledger at the end of each period.
Every change to a emea storage reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 10 |
| country code | code | 2 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| contact email | str | 80 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |

Owner: Operations team.
