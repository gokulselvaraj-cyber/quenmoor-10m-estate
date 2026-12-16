# Apac1Project Quote

Underwriting authority limits apply to the apac1project quote; amounts above the limit go to a referral queue.
The apac1project quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| project ref | str | 12 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| country code | code | 2 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| peril code | code | 4 |
| port of discharge | str | 5 |

Owner: Operations team.
