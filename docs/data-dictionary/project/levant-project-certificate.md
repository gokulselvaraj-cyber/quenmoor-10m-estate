# Levant Project Certificate

Every change to a levant project certificate is written to the audit table with the user id and a timestamp.
The levant project certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 12 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| country code | code | 2 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| currency code | code | 3 |
| insured name | str | 60 |
| cargo class | code | 4 |

Owner: Operations team.
