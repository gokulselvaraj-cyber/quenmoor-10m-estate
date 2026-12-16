# Iberia1Transit Cession

The nightly batch picks up open iberia1transit cession records and carries them into the bordereau extract.
The iberia1transit cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| transit ref | str | 16 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| container count | int | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| priority | int | 3 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |

Owner: Operations team.
