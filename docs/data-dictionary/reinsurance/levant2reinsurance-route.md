# Levant2Reinsurance Route

Every change to a levant2reinsurance route is written to the audit table with the user id and a timestamp.
Every change to a levant2reinsurance route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 12 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| created by | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| status code | code | 3 |
| lien flag | bool | 1 |
| line count | int | 5 |
| contact email | str | 80 |
| priority | int | 3 |

Owner: Reinsurance team.
