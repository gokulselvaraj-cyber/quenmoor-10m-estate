# Emea Liability Route

Finance reconciles the emea liability route totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea liability route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| contact email | str | 80 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| effective date | date | 8 |
| reserve amount | dec | 15 |

Owner: Finance team.
