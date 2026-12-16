# Iberia1Broker Tariff

The nightly batch picks up open iberia1broker tariff records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1broker tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 12 |
| currency code | code | 3 |
| priority | int | 3 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |

Owner: Operations team.
