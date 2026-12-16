# Baltic Broker Statement

Every change to a baltic broker statement is written to the audit table with the user id and a timestamp.
Every change to a baltic broker statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 16 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| peril code | code | 4 |
| status code | code | 3 |
| line count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Claims team.
