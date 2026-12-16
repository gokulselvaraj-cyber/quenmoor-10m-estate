# Amer1Hull Policy

Every change to a amer1hull policy is written to the audit table with the user id and a timestamp.
The amer1hull policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 10 |
| voyage ref | str | 16 |
| priority | int | 3 |
| created by | str | 12 |
| port of discharge | str | 5 |
| country code | code | 2 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| status code | code | 3 |
| created ts | ts | 26 |

Owner: Underwriting team.
