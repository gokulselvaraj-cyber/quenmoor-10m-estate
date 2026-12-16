# Nordic1Cargo Vessel

The nordic1cargo vessel is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1cargo vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 16 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| approved flag | bool | 1 |

Owner: Operations team.
