# Apac Cargo Manifest

Finance reconciles the apac cargo manifest totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac cargo manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 12 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| created by | str | 12 |
| priority | int | 3 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| effective date | date | 8 |
| country code | code | 2 |

Owner: Operations team.
