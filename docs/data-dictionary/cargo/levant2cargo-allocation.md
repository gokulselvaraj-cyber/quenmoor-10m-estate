# Levant2Cargo Allocation

Every change to a levant2cargo allocation is written to the audit table with the user id and a timestamp.
Every change to a levant2cargo allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| country code | code | 2 |
| container count | int | 5 |
| created ts | ts | 26 |

Owner: Underwriting team.
