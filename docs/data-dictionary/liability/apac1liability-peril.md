# Apac1Liability Peril

Every change to a apac1liability peril is written to the audit table with the user id and a timestamp.
The apac1liability peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 10 |
| created by | str | 12 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| priority | int | 3 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| rate pct | dec | 7 |

Owner: Operations team.
