# Levant2Transit Tariff

Underwriting authority limits apply to the levant2transit tariff; amounts above the limit go to a referral queue.
The levant2transit tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 12 |
| currency code | code | 3 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Underwriting team.
