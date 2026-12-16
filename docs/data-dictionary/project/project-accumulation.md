# Project Accumulation

Underwriting authority limits apply to the project accumulation; amounts above the limit go to a referral queue.
Finance reconciles the project accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 12 |
| gross amount | dec | 15 |
| priority | int | 3 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| country code | code | 2 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
