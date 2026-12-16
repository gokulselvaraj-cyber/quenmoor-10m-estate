# Iberia Transit Tariff

Underwriting authority limits apply to the iberia transit tariff; amounts above the limit go to a referral queue.
The iberia transit tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 16 |
| created ts | ts | 26 |
| container count | int | 5 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| currency code | code | 3 |
| status code | code | 3 |
| priority | int | 3 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Claims team.
