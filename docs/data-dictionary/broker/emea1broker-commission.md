# Emea1Broker Commission

Every change to a emea1broker commission is written to the audit table with the user id and a timestamp.
Every change to a emea1broker commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 10 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| container count | int | 5 |
| status code | code | 3 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Finance team.
