# Nordic1Storage Certificate

The nordic1storage certificate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1storage certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 16 |
| created by | str | 12 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| priority | int | 3 |
| container count | int | 5 |
| gross amount | dec | 15 |

Owner: Underwriting team.
