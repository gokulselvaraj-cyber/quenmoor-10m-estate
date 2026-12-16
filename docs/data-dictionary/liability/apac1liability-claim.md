# Apac1Liability Claim

The apac1liability claim is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1liability claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 12 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| container count | int | 5 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |

Owner: Operations team.
