# Levant Reinsurance Coverage

Finance reconciles the levant reinsurance coverage totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant reinsurance coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 16 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| effective date | date | 8 |

Owner: Underwriting team.
