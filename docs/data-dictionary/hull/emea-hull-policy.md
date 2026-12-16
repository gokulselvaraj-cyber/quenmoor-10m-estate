# Emea Hull Policy

The emea hull policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea hull policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 10 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| insured name | str | 60 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| status code | code | 3 |

Owner: Operations team.
