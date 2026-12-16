# Iberia Transit Endorsement

Underwriting authority limits apply to the iberia transit endorsement; amounts above the limit go to a referral queue.
The iberia transit endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 12 |
| contact email | str | 80 |
| line count | int | 5 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
