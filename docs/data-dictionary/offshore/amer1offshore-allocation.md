# Amer1Offshore Allocation

The amer1offshore allocation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1offshore allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 12 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| priority | int | 3 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| country code | code | 2 |
| gross weight kg | dec | 11 |

Owner: Operations team.
