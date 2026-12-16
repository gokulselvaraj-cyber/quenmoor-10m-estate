# Baltic Reinsurance Warranty

Finance reconciles the baltic reinsurance warranty totals against the ledger at the end of each period.
The baltic reinsurance warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| reinsurance ref | str | 16 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |

Owner: Operations team.
