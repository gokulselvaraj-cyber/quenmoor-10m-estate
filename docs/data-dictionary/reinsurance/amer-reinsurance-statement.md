# Amer Reinsurance Statement

The amer reinsurance statement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer reinsurance statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| priority | int | 3 |
| peril code | code | 4 |
| currency code | code | 3 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |

Owner: Operations team.
