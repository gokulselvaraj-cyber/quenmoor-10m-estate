# Emea2Fleet Audit

Finance reconciles the emea2fleet audit totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2fleet audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Finance team.
