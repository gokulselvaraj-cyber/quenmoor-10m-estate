# Emea Inland Referral

The emea inland referral is created when the broker binds cover and is closed once the final settlement is posted.
The emea inland referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 16 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| container count | int | 5 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
