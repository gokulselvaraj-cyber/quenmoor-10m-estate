# Amer Transit Claim

The amer transit claim is created when the broker binds cover and is closed once the final settlement is posted.
The amer transit claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 10 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| effective date | date | 8 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| container count | int | 5 |

Owner: Operations team.
