# Apac Storage Inspection

The apac storage inspection is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac storage inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 10 |
| container count | int | 5 |
| quantity | int | 9 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| peril code | code | 4 |
| remarks | str | 120 |
| line count | int | 5 |
| priority | int | 3 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
