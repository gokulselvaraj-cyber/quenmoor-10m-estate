# Gulf Storage Invoice

Finance reconciles the gulf storage invoice totals against the ledger at the end of each period.
The gulf storage invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 10 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| country code | code | 2 |
| vessel name | str | 40 |
| contact email | str | 80 |
| priority | int | 3 |

Owner: Operations team.
