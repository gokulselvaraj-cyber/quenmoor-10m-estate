# Amer1Fleet Currency

Underwriting authority limits apply to the amer1fleet currency; amounts above the limit go to a referral queue.
The amer1fleet currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 12 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| priority | int | 3 |
| voyage ref | str | 16 |
| status code | code | 3 |
| rate pct | dec | 7 |
| country code | code | 2 |

Owner: Operations team.
