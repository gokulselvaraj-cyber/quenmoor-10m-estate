# Apac Transit Coverage

The apac transit coverage is created when the broker binds cover and is closed once the final settlement is posted.
The apac transit coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| transit ref | str | 12 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| effective date | date | 8 |
| quantity | int | 9 |
| broker ref | str | 14 |
| priority | int | 3 |

Owner: Reinsurance team.
