# Emea Cargo Tariff

Underwriting authority limits apply to the emea cargo tariff; amounts above the limit go to a referral queue.
The emea cargo tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 16 |
| cargo class | code | 4 |
| country code | code | 2 |
| status code | code | 3 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| line count | int | 5 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| expiry date | date | 8 |
| container count | int | 5 |

Owner: Underwriting team.
