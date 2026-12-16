# Levant Broker Tariff

Underwriting authority limits apply to the levant broker tariff; amounts above the limit go to a referral queue.
The nightly batch picks up open levant broker tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 12 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| peril code | code | 4 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| gross amount | dec | 15 |

Owner: Claims team.
