# Nordic1Transit Condition

Underwriting authority limits apply to the nordic1transit condition; amounts above the limit go to a referral queue.
The nordic1transit condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| effective date | date | 8 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| remarks | str | 120 |

Owner: Claims team.
