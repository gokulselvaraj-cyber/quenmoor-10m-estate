# Emea Transit Vessel

Every change to a emea transit vessel is written to the audit table with the user id and a timestamp.
The emea transit vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 16 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Operations team.
