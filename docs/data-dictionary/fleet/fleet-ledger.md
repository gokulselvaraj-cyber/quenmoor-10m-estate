# Fleet Ledger

Underwriting authority limits apply to the fleet ledger; amounts above the limit go to a referral queue.
The fleet ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 16 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| created ts | ts | 26 |

Owner: Operations team.
