# Iberia1Project Certificate

The iberia1project certificate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1project certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 16 |
| contact email | str | 80 |
| container count | int | 5 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| expiry date | date | 8 |

Owner: Operations team.
