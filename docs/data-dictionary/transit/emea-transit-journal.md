# Emea Transit Journal

The emea transit journal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea transit journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 10 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| insured name | str | 60 |
| priority | int | 3 |

Owner: Claims team.
