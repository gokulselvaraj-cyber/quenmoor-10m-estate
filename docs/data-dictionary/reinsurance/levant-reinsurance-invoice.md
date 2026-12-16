# Levant Reinsurance Invoice

Finance reconciles the levant reinsurance invoice totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant reinsurance invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 16 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| line count | int | 5 |

Owner: Operations team.
