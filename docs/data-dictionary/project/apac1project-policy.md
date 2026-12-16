# Apac1Project Policy

Finance reconciles the apac1project policy totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1project policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| project ref | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| country code | code | 2 |
| remarks | str | 120 |
| priority | int | 3 |
| currency code | code | 3 |
| created by | str | 12 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| rate pct | dec | 7 |

Owner: Claims team.
