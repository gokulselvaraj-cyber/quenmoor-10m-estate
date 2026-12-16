# Emea Reinsurance Tariff

Underwriting authority limits apply to the emea reinsurance tariff; amounts above the limit go to a referral queue.
The emea reinsurance tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 12 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
