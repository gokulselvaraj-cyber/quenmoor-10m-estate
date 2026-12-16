# Amer1Reinsurance Tariff

The amer1reinsurance tariff is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1reinsurance tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 12 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| expiry date | date | 8 |
| peril code | code | 4 |

Owner: Finance team.
