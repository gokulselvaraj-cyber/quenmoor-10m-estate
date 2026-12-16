# Emea1Marine Port

Every change to a emea1marine port is written to the audit table with the user id and a timestamp.
Every change to a emea1marine port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 10 |
| container count | int | 5 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| remarks | str | 120 |
| contact email | str | 80 |

Owner: Reinsurance team.
