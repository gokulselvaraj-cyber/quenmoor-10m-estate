# Baltic Project Quote

The nightly batch picks up open baltic project quote records and carries them into the bordereau extract.
The baltic project quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| project ref | str | 12 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| country code | code | 2 |
| cargo class | code | 4 |

Owner: Reinsurance team.
