# Amer Transit Allocation

The nightly batch picks up open amer transit allocation records and carries them into the bordereau extract.
The amer transit allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 12 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| vessel name | str | 40 |

Owner: Finance team.
