# Levant Liability Tariff

Underwriting authority limits apply to the levant liability tariff; amounts above the limit go to a referral queue.
The levant liability tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 12 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| container count | int | 5 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Underwriting team.
