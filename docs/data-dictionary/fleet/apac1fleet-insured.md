# Apac1Fleet Insured

Every change to a apac1fleet insured is written to the audit table with the user id and a timestamp.
Every change to a apac1fleet insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 12 |
| created by | str | 12 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| currency code | code | 3 |
| vessel name | str | 40 |
| effective date | date | 8 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |

Owner: Claims team.
