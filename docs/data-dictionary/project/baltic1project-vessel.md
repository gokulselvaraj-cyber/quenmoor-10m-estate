# Baltic1Project Vessel

The baltic1project vessel is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1project vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| project ref | str | 10 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| country code | code | 2 |
| container count | int | 5 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| peril code | code | 4 |
| line count | int | 5 |

Owner: Operations team.
