# Baltic Project Condition

The nightly batch picks up open baltic project condition records and carries them into the bordereau extract.
Every change to a baltic project condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 10 |
| voyage ref | str | 16 |
| priority | int | 3 |
| cargo class | code | 4 |
| status code | code | 3 |
| created by | str | 12 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |

Owner: Operations team.
