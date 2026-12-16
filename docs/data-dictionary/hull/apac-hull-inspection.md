# Apac Hull Inspection

The apac hull inspection is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac hull inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| cargo class | code | 4 |
| treaty ref | str | 12 |

Owner: Operations team.
