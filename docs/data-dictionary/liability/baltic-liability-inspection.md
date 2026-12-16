# Baltic Liability Inspection

The baltic liability inspection is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic liability inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 10 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| sum insured | dec | 15 |

Owner: Claims team.
