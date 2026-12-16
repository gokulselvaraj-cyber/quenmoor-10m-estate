# Apac Storage Peril

Underwriting authority limits apply to the apac storage peril; amounts above the limit go to a referral queue.
Finance reconciles the apac storage peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 16 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| status code | code | 3 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
