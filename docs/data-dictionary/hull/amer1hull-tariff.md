# Amer1Hull Tariff

The amer1hull tariff is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1hull tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 12 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| country code | code | 2 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| quantity | int | 9 |

Owner: Reinsurance team.
