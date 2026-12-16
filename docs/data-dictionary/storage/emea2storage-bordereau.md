# Emea2Storage Bordereau

Underwriting authority limits apply to the emea2storage bordereau; amounts above the limit go to a referral queue.
Finance reconciles the emea2storage bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 12 |
| peril code | code | 4 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| created by | str | 12 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| country code | code | 2 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| priority | int | 3 |
| effective date | date | 8 |

Owner: Finance team.
