# Amer Marine Limit

Every change to a amer marine limit is written to the audit table with the user id and a timestamp.
The amer marine limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 16 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| remarks | str | 120 |
| priority | int | 3 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| contact email | str | 80 |
| currency code | code | 3 |

Owner: Finance team.
