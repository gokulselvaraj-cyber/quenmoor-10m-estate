# Amer Broker Condition

Finance reconciles the amer broker condition totals against the ledger at the end of each period.
The amer broker condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| country code | code | 2 |
| status code | code | 3 |
| effective date | date | 8 |

Owner: Finance team.
