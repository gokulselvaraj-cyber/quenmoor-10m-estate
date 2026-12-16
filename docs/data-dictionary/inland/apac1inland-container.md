# Apac1Inland Container

The apac1inland container is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1inland container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 10 |
| broker ref | str | 14 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| approved flag | bool | 1 |

Owner: Operations team.
