# Levant Transit Allocation

The levant transit allocation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant transit allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |
| effective date | date | 8 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |

Owner: Claims team.
