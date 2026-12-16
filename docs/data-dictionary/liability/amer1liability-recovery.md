# Amer1Liability Recovery

Every change to a amer1liability recovery is written to the audit table with the user id and a timestamp.
The amer1liability recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 12 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| line count | int | 5 |
| status code | code | 3 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Claims team.
