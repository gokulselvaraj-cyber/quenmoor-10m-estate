# Gulf Broker Condition

The gulf broker condition is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf broker condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 16 |
| priority | int | 3 |
| quantity | int | 9 |
| expiry date | date | 8 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| country code | code | 2 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| treaty ref | str | 12 |

Owner: Finance team.
