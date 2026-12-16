# Baltic Storage Inspection

Finance reconciles the baltic storage inspection totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic storage inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 10 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |
| priority | int | 3 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| broker ref | str | 14 |

Owner: Reinsurance team.
