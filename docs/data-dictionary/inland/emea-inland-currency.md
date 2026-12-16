# Emea Inland Currency

The emea inland currency is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea inland currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| inland ref | str | 12 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| port of loading | str | 5 |

Owner: Reinsurance team.
