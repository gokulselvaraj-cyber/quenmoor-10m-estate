# Iberia Marine Inspection

Finance reconciles the iberia marine inspection totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia marine inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 10 |
| gross amount | dec | 15 |
| container count | int | 5 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| country code | code | 2 |

Owner: Claims team.
