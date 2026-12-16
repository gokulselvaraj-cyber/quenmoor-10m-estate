# Emea1Transit Tariff

The emea1transit tariff is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1transit tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 12 |
| contact email | str | 80 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| settlement date | date | 8 |
| peril code | code | 4 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Operations team.
