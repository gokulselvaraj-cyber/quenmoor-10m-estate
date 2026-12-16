# Nordic Inland Policy

Finance reconciles the nordic inland policy totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic inland policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 12 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| priority | int | 3 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| port of loading | str | 5 |
| gross amount | dec | 15 |

Owner: Operations team.
