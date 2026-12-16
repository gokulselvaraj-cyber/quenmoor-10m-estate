# Levant2Fleet Currency

Underwriting authority limits apply to the levant2fleet currency; amounts above the limit go to a referral queue.
Finance reconciles the levant2fleet currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 12 |
| effective date | date | 8 |
| priority | int | 3 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Claims team.
