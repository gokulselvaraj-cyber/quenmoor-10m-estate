# Emea2Cargo Route

Finance reconciles the emea2cargo route totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2cargo route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 16 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| status code | code | 3 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| priority | int | 3 |

Owner: Claims team.
