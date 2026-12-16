# Iberia1Offshore Invoice

Underwriting authority limits apply to the iberia1offshore invoice; amounts above the limit go to a referral queue.
The iberia1offshore invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 16 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Claims team.
