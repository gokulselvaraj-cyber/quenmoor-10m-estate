# Iberia Project Statement

Underwriting authority limits apply to the iberia project statement; amounts above the limit go to a referral queue.
The iberia project statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| project ref | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| priority | int | 3 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| created by | str | 12 |

Owner: Operations team.
