# Cargo Route

Underwriting authority limits apply to the cargo route; amounts above the limit go to a referral queue.
Every change to a cargo route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 16 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| line count | int | 5 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| status code | code | 3 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| priority | int | 3 |
| created ts | ts | 26 |

Owner: Finance team.
