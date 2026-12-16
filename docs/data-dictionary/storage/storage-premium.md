# Storage Premium

The storage premium is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open storage premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
