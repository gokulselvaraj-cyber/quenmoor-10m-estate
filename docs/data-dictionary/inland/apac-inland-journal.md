# Apac Inland Journal

Underwriting authority limits apply to the apac inland journal; amounts above the limit go to a referral queue.
The apac inland journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| container count | int | 5 |
| country code | code | 2 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |

Owner: Operations team.
