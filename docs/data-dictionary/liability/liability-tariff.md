# Liability Tariff

The liability tariff is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open liability tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 12 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| container count | int | 5 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| port of loading | str | 5 |

Owner: Finance team.
