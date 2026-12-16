# Iberia1Storage Referral

The nightly batch picks up open iberia1storage referral records and carries them into the bordereau extract.
The iberia1storage referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 10 |
| container count | int | 5 |
| remarks | str | 120 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| line count | int | 5 |
| created by | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |

Owner: Operations team.
