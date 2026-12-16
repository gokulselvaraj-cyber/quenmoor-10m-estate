# Levant2Transit Condition

Every change to a levant2transit condition is written to the audit table with the user id and a timestamp.
The levant2transit condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 10 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| status code | code | 3 |
| priority | int | 3 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Operations team.
