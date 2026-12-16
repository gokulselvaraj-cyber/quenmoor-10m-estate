# Amer1Offshore Cancellation

The amer1offshore cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1offshore cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| offshore ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| priority | int | 3 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| created by | str | 12 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
