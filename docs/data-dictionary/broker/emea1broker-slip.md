# Emea1Broker Slip

The emea1broker slip is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1broker slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 12 |
| country code | code | 2 |
| status code | code | 3 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| gross amount | dec | 15 |

Owner: Operations team.
