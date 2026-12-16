# Iberia Fleet Clause

Finance reconciles the iberia fleet clause totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia fleet clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 12 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| broker ref | str | 14 |

Owner: Reinsurance team.
