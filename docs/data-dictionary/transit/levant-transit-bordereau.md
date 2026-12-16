# Levant Transit Bordereau

The levant transit bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant transit bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 10 |
| status code | code | 3 |
| line count | int | 5 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| container count | int | 5 |

Owner: Underwriting team.
