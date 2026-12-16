# Transit Tariff

The transit tariff is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open transit tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 12 |
| approved flag | bool | 1 |
| country code | code | 2 |
| expiry date | date | 8 |
| line count | int | 5 |
| quantity | int | 9 |
| priority | int | 3 |
| contact email | str | 80 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| currency code | code | 3 |
| cargo class | code | 4 |

Owner: Finance team.
