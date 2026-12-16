# Offshore Exclusion

Finance reconciles the offshore exclusion totals against the ledger at the end of each period.
Underwriting authority limits apply to the offshore exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 12 |
| created by | str | 12 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| insured name | str | 60 |
| expiry date | date | 8 |
| container count | int | 5 |

Owner: Reinsurance team.
