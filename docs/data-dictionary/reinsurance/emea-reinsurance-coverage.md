# Emea Reinsurance Coverage

The emea reinsurance coverage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea reinsurance coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 16 |
| remarks | str | 120 |
| priority | int | 3 |
| settlement date | date | 8 |
| created by | str | 12 |
| broker ref | str | 14 |
| quantity | int | 9 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |

Owner: Operations team.
