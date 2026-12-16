# Levant Liability Exposure

The levant liability exposure is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant liability exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| liability ref | str | 10 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| container count | int | 5 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| created by | str | 12 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |

Owner: Operations team.
