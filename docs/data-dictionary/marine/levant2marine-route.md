# Levant2Marine Route

Every change to a levant2marine route is written to the audit table with the user id and a timestamp.
The levant2marine route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| marine ref | str | 12 |
| vessel name | str | 40 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| line count | int | 5 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| peril code | code | 4 |
| container count | int | 5 |

Owner: Reinsurance team.
