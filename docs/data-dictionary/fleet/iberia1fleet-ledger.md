# Iberia1Fleet Ledger

The iberia1fleet ledger is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1fleet ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 16 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| status code | code | 3 |
| approved flag | bool | 1 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Operations team.
