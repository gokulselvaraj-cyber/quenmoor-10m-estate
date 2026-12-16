# Levant Fleet Port

Underwriting authority limits apply to the levant fleet port; amounts above the limit go to a referral queue.
The levant fleet port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 12 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| insured name | str | 60 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| container count | int | 5 |
| contact email | str | 80 |
| lien flag | bool | 1 |

Owner: Finance team.
