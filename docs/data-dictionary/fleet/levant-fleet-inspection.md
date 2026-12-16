# Levant Fleet Inspection

Underwriting authority limits apply to the levant fleet inspection; amounts above the limit go to a referral queue.
The levant fleet inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 12 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| line count | int | 5 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| status code | code | 3 |

Owner: Operations team.
