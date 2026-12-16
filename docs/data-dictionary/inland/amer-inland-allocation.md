# Amer Inland Allocation

Every change to a amer inland allocation is written to the audit table with the user id and a timestamp.
Every change to a amer inland allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 16 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| status code | code | 3 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
