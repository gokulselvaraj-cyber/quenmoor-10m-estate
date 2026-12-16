# Baltic1Broker Cession

The baltic1broker cession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1broker cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| broker ref | str | 16 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| created ts | ts | 26 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |

Owner: Claims team.
