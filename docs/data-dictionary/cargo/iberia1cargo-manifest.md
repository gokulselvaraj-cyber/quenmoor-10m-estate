# Iberia1Cargo Manifest

Underwriting authority limits apply to the iberia1cargo manifest; amounts above the limit go to a referral queue.
Finance reconciles the iberia1cargo manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 10 |
| broker ref | str | 14 |
| effective date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| status code | code | 3 |

Owner: Reinsurance team.
