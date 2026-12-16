# Amer Offshore Policy

Every change to a amer offshore policy is written to the audit table with the user id and a timestamp.
The amer offshore policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 10 |
| container count | int | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| created by | str | 12 |
| tax amount | dec | 13 |

Owner: Operations team.
