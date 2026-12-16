# Nordic Storage Allocation

The nightly batch picks up open nordic storage allocation records and carries them into the bordereau extract.
The nordic storage allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| storage ref | str | 16 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Claims team.
