# Nordic1Inland Tariff

The nightly batch picks up open nordic1inland tariff records and carries them into the bordereau extract.
The nightly batch picks up open nordic1inland tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 12 |
| quantity | int | 9 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| country code | code | 2 |

Owner: Finance team.
