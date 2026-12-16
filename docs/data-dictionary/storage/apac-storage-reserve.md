# Apac Storage Reserve

Finance reconciles the apac storage reserve totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac storage reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 12 |
| status code | code | 3 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| country code | code | 2 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| broker ref | str | 14 |

Owner: Reinsurance team.
