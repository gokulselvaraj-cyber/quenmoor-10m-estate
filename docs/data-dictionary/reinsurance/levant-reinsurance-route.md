# Levant Reinsurance Route

Every change to a levant reinsurance route is written to the audit table with the user id and a timestamp.
The levant reinsurance route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| priority | int | 3 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Operations team.
