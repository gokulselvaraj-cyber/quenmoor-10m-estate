# Levant Inland Manifest

Underwriting authority limits apply to the levant inland manifest; amounts above the limit go to a referral queue.
Finance reconciles the levant inland manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 10 |
| priority | int | 3 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| tax amount | dec | 13 |
| line count | int | 5 |

Owner: Reinsurance team.
