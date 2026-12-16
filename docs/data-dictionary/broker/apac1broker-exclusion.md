# Apac1Broker Exclusion

The apac1broker exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1broker exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 10 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |

Owner: Operations team.
