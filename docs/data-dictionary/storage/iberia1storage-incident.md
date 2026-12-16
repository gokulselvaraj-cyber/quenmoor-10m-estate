# Iberia1Storage Incident

Underwriting authority limits apply to the iberia1storage incident; amounts above the limit go to a referral queue.
Finance reconciles the iberia1storage incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 12 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| container count | int | 5 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
