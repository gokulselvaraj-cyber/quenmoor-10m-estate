# Levant2Inland Condition

Finance reconciles the levant2inland condition totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2inland condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 12 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| created by | str | 12 |
| insured name | str | 60 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| vessel name | str | 40 |

Owner: Reinsurance team.
