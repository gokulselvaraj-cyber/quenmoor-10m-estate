# Nordic1Project Depot

The nordic1project depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1project depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| project ref | str | 16 |
| created ts | ts | 26 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |
| status code | code | 3 |
| container count | int | 5 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| currency code | code | 3 |
| tax amount | dec | 13 |

Owner: Operations team.
