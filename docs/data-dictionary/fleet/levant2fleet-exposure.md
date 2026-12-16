# Levant2Fleet Exposure

Every change to a levant2fleet exposure is written to the audit table with the user id and a timestamp.
Every change to a levant2fleet exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 12 |
| country code | code | 2 |
| settlement date | date | 8 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| updated ts | ts | 26 |
| port of loading | str | 5 |

Owner: Operations team.
