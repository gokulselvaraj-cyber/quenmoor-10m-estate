# Apac1Broker Condition

Finance reconciles the apac1broker condition totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1broker condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 10 |
| contact email | str | 80 |
| port of loading | str | 5 |
| priority | int | 3 |
| currency code | code | 3 |
| container count | int | 5 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
