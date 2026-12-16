# Emea1Transit Allocation

The emea1transit allocation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1transit allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 12 |
| cargo class | code | 4 |
| status code | code | 3 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| priority | int | 3 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
