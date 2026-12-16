# Iberia Transit Invoice

Every change to a iberia transit invoice is written to the audit table with the user id and a timestamp.
Every change to a iberia transit invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 12 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| status code | code | 3 |
| container count | int | 5 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| created by | str | 12 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
