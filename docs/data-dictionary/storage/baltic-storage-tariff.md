# Baltic Storage Tariff

Finance reconciles the baltic storage tariff totals against the ledger at the end of each period.
The baltic storage tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 10 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| container count | int | 5 |
| status code | code | 3 |
| currency code | code | 3 |
| created by | str | 12 |
| quantity | int | 9 |

Owner: Claims team.
