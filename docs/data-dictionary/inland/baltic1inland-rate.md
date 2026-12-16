# Baltic1Inland Rate

The baltic1inland rate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1inland rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 10 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| line count | int | 5 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| contact email | str | 80 |

Owner: Underwriting team.
