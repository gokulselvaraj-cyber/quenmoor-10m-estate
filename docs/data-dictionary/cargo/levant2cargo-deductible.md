# Levant2Cargo Deductible

Finance reconciles the levant2cargo deductible totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2cargo deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 10 |
| country code | code | 2 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Claims team.
