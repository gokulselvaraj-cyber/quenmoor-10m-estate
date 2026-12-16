# Emea Reinsurance Referral

The emea reinsurance referral is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea reinsurance referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| reinsurance ref | str | 12 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |

Owner: Operations team.
