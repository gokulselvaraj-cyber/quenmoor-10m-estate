# Apac Reinsurance Policy

Finance reconciles the apac reinsurance policy totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac reinsurance policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 16 |
| priority | int | 3 |
| status code | code | 3 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| gross amount | dec | 15 |

Owner: Finance team.
