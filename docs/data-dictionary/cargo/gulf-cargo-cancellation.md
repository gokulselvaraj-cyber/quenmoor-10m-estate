# Gulf Cargo Cancellation

The gulf cargo cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf cargo cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 16 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| priority | int | 3 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| country code | code | 2 |

Owner: Claims team.
