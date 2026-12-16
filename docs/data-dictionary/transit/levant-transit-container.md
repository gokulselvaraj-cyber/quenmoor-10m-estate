# Levant Transit Container

The levant transit container is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant transit container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 12 |
| peril code | code | 4 |
| status code | code | 3 |
| rate pct | dec | 7 |
| container count | int | 5 |
| priority | int | 3 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| currency code | code | 3 |

Owner: Operations team.
