# Levant Cargo Document

Underwriting authority limits apply to the levant cargo document; amounts above the limit go to a referral queue.
Finance reconciles the levant cargo document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 16 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| container count | int | 5 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Claims team.
