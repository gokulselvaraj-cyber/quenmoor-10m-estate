# Gulf Storage Renewal

The gulf storage renewal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf storage renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |

Owner: Claims team.
