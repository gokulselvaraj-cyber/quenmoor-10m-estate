# Amer Cargo Journal

Every change to a amer cargo journal is written to the audit table with the user id and a timestamp.
The amer cargo journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 16 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| country code | code | 2 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| quantity | int | 9 |

Owner: Operations team.
