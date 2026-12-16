# Levant Fleet Currency

The levant fleet currency is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant fleet currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 12 |
| country code | code | 2 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| created by | str | 12 |
| container count | int | 5 |
| priority | int | 3 |
| rate pct | dec | 7 |

Owner: Underwriting team.
