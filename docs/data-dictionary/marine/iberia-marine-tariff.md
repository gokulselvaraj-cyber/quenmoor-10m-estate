# Iberia Marine Tariff

The iberia marine tariff is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia marine tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 10 |
| contact email | str | 80 |
| status code | code | 3 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| priority | int | 3 |

Owner: Claims team.
