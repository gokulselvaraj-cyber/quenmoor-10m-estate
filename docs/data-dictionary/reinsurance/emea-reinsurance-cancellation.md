# Emea Reinsurance Cancellation

Every change to a emea reinsurance cancellation is written to the audit table with the user id and a timestamp.
The emea reinsurance cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| reinsurance ref | str | 12 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| line count | int | 5 |
| remarks | str | 120 |
| quantity | int | 9 |
| effective date | date | 8 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| cargo class | code | 4 |

Owner: Claims team.
