# Nordic Storage Payment

Every change to a nordic storage payment is written to the audit table with the user id and a timestamp.
Every change to a nordic storage payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 10 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| quantity | int | 9 |
| broker ref | str | 14 |
| status code | code | 3 |
| insured name | str | 60 |
| cargo class | code | 4 |
| treaty ref | str | 12 |

Owner: Finance team.
