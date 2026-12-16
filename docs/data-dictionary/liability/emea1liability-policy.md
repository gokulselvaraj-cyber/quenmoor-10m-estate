# Emea1Liability Policy

The emea1liability policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1liability policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 10 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| created by | str | 12 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| status code | code | 3 |

Owner: Claims team.
