# Baltic1Reinsurance Certificate

Every change to a baltic1reinsurance certificate is written to the audit table with the user id and a timestamp.
The baltic1reinsurance certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 16 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| priority | int | 3 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| cargo class | code | 4 |

Owner: Operations team.
