# Emea2Project Condition

Finance reconciles the emea2project condition totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2project condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 10 |
| settlement date | date | 8 |
| container count | int | 5 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |

Owner: Operations team.
