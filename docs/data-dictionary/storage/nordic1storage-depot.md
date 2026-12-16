# Nordic1Storage Depot

The nordic1storage depot is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1storage depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 16 |
| container count | int | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| quantity | int | 9 |

Owner: Finance team.
