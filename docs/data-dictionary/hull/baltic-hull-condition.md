# Baltic Hull Condition

Underwriting authority limits apply to the baltic hull condition; amounts above the limit go to a referral queue.
Finance reconciles the baltic hull condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 10 |
| quantity | int | 9 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| priority | int | 3 |
| country code | code | 2 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |

Owner: Operations team.
