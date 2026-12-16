# Amer Reinsurance Cancellation

Underwriting authority limits apply to the amer reinsurance cancellation; amounts above the limit go to a referral queue.
The amer reinsurance cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| created by | str | 12 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| peril code | code | 4 |
| currency code | code | 3 |
| priority | int | 3 |

Owner: Reinsurance team.
