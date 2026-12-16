# Levant Storage Reserve

Every change to a levant storage reserve is written to the audit table with the user id and a timestamp.
The levant storage reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 16 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |
| contact email | str | 80 |

Owner: Claims team.
