# Levant2Reinsurance Rate

Every change to a levant2reinsurance rate is written to the audit table with the user id and a timestamp.
The levant2reinsurance rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 16 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| remarks | str | 120 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| line count | int | 5 |
| priority | int | 3 |

Owner: Claims team.
