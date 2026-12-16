# Iberia Hull Voyage

The nightly batch picks up open iberia hull voyage records and carries them into the bordereau extract.
Every change to a iberia hull voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 16 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| container count | int | 5 |
| priority | int | 3 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Underwriting team.
