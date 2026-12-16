# Iberia1Inland Audit

Underwriting authority limits apply to the iberia1inland audit; amounts above the limit go to a referral queue.
Finance reconciles the iberia1inland audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 16 |
| line count | int | 5 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| effective date | date | 8 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| container count | int | 5 |

Owner: Claims team.
