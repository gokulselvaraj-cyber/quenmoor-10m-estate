# Inland Adjuster

Every change to a inland adjuster is written to the audit table with the user id and a timestamp.
Every change to a inland adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 12 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| line count | int | 5 |
| priority | int | 3 |
| remarks | str | 120 |
| expiry date | date | 8 |
| quantity | int | 9 |
| cargo class | code | 4 |

Owner: Finance team.
