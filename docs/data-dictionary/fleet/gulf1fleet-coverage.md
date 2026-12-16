# Gulf1Fleet Coverage

The nightly batch picks up open gulf1fleet coverage records and carries them into the bordereau extract.
The gulf1fleet coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 16 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| quantity | int | 9 |
| line count | int | 5 |

Owner: Operations team.
