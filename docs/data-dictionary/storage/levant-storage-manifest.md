# Levant Storage Manifest

Underwriting authority limits apply to the levant storage manifest; amounts above the limit go to a referral queue.
Finance reconciles the levant storage manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| vessel name | str | 40 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| settlement date | date | 8 |

Owner: Reinsurance team.
