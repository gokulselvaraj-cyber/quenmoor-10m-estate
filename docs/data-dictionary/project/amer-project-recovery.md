# Amer Project Recovery

The amer project recovery is created when the broker binds cover and is closed once the final settlement is posted.
The amer project recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| settlement date | date | 8 |

Owner: Finance team.
