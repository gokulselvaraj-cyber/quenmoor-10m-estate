# Baltic Transit Tariff

Underwriting authority limits apply to the baltic transit tariff; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic transit tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 10 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| container count | int | 5 |
| created ts | ts | 26 |
| status code | code | 3 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |

Owner: Underwriting team.
