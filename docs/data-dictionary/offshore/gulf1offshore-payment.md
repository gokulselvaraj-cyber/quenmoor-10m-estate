# Gulf1Offshore Payment

Every change to a gulf1offshore payment is written to the audit table with the user id and a timestamp.
The gulf1offshore payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 12 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| priority | int | 3 |
| peril code | code | 4 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
