# Baltic Liability Audit

The baltic liability audit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic liability audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 10 |
| created ts | ts | 26 |
| priority | int | 3 |
| currency code | code | 3 |
| peril code | code | 4 |
| created by | str | 12 |
| contact email | str | 80 |
| cargo class | code | 4 |

Owner: Reinsurance team.
