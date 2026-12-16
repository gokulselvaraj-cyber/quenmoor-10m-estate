# Iberia Fleet Slip

Every change to a iberia fleet slip is written to the audit table with the user id and a timestamp.
The iberia fleet slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 12 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| line count | int | 5 |
| status code | code | 3 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| priority | int | 3 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Operations team.
