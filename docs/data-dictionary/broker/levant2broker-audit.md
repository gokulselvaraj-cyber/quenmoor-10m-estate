# Levant2Broker Audit

The levant2broker audit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2broker audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 10 |
| created ts | ts | 26 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
