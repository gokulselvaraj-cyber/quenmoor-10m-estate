# Apac1Fleet Renewal

Every change to a apac1fleet renewal is written to the audit table with the user id and a timestamp.
Every change to a apac1fleet renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| line count | int | 5 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| priority | int | 3 |
| created by | str | 12 |

Owner: Finance team.
