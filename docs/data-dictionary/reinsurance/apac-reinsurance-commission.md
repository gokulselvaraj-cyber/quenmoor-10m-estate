# Apac Reinsurance Commission

The apac reinsurance commission is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac reinsurance commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 10 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| container count | int | 5 |
| status code | code | 3 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |

Owner: Claims team.
