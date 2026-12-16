# Emea Broker Tariff

The emea broker tariff is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea broker tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 12 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| cargo class | code | 4 |

Owner: Operations team.
