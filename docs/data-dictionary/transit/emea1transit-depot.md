# Emea1Transit Depot

Every change to a emea1transit depot is written to the audit table with the user id and a timestamp.
Every change to a emea1transit depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 12 |
| settlement date | date | 8 |
| remarks | str | 120 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |

Owner: Finance team.
