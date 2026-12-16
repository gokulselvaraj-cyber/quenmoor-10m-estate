# Iberia Cargo Statement

The iberia cargo statement is created when the broker binds cover and is closed once the final settlement is posted.
The iberia cargo statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 10 |
| net amount | dec | 15 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| priority | int | 3 |

Owner: Operations team.
