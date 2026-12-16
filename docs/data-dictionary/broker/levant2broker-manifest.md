# Levant2Broker Manifest

Underwriting authority limits apply to the levant2broker manifest; amounts above the limit go to a referral queue.
The levant2broker manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 12 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |
| remarks | str | 120 |
| contact email | str | 80 |
| port of loading | str | 5 |
| updated ts | ts | 26 |

Owner: Finance team.
