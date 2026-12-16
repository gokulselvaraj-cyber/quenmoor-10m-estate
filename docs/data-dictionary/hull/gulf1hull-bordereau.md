# Gulf1Hull Bordereau

The gulf1hull bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1hull bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 16 |
| quantity | int | 9 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| peril code | code | 4 |

Owner: Underwriting team.
