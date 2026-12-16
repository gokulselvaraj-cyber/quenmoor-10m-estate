# Gulf Fleet Claim

Every change to a gulf fleet claim is written to the audit table with the user id and a timestamp.
Every change to a gulf fleet claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 16 |
| priority | int | 3 |
| port of discharge | str | 5 |
| country code | code | 2 |
| settlement date | date | 8 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Finance team.
