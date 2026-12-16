# Apac1Broker Audit

The apac1broker audit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1broker audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 16 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |

Owner: Operations team.
