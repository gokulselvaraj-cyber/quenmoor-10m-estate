# Emea1Hull Recovery

The emea1hull recovery is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1hull recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 16 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| port of discharge | str | 5 |

Owner: Underwriting team.
