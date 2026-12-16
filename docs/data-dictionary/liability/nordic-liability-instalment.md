# Nordic Liability Instalment

The nordic liability instalment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic liability instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 10 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| deductible amount | dec | 15 |

Owner: Claims team.
