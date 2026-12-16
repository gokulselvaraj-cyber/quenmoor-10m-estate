# Apac Marine Limit

The apac marine limit is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac marine limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 16 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| created by | str | 12 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| priority | int | 3 |

Owner: Underwriting team.
