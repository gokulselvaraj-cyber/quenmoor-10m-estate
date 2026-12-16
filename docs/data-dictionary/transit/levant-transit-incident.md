# Levant Transit Incident

Every change to a levant transit incident is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant transit incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 10 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| container count | int | 5 |
| peril code | code | 4 |
| status code | code | 3 |

Owner: Claims team.
