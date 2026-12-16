# Apac1Hull Vessel

The apac1hull vessel is created when the broker binds cover and is closed once the final settlement is posted.
The apac1hull vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 10 |
| currency code | code | 3 |
| effective date | date | 8 |
| expiry date | date | 8 |
| quantity | int | 9 |
| container count | int | 5 |
| line count | int | 5 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| settlement date | date | 8 |

Owner: Reinsurance team.
