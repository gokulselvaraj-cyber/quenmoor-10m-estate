# Iberia Hull Referral

Finance reconciles the iberia hull referral totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia hull referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 12 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| container count | int | 5 |
| broker ref | str | 14 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| expiry date | date | 8 |
| currency code | code | 3 |
| surveyor ref | str | 12 |

Owner: Claims team.
