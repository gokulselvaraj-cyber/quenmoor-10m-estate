# Nordic Storage Binder

The nordic storage binder is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic storage binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 12 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| line count | int | 5 |
| broker ref | str | 14 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |

Owner: Finance team.
