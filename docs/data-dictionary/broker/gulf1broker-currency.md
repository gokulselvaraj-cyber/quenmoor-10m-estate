# Gulf1Broker Currency

Every change to a gulf1broker currency is written to the audit table with the user id and a timestamp.
The gulf1broker currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 12 |
| country code | code | 2 |
| quantity | int | 9 |
| priority | int | 3 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |

Owner: Claims team.
