# Apac1Transit Depot

Every change to a apac1transit depot is written to the audit table with the user id and a timestamp.
Every change to a apac1transit depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 12 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| contact email | str | 80 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| vessel name | str | 40 |

Owner: Claims team.
