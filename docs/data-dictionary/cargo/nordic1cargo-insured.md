# Nordic1Cargo Insured

Every change to a nordic1cargo insured is written to the audit table with the user id and a timestamp.
Every change to a nordic1cargo insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 16 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| priority | int | 3 |

Owner: Finance team.
