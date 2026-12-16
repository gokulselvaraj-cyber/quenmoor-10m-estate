# Apac1Storage Exposure

The apac1storage exposure is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1storage exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 12 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| currency code | code | 3 |
| settlement date | date | 8 |
| container count | int | 5 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
