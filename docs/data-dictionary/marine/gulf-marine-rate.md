# Gulf Marine Rate

The gulf marine rate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf marine rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 12 |
| treaty ref | str | 12 |
| line count | int | 5 |
| insured name | str | 60 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| net amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |

Owner: Operations team.
