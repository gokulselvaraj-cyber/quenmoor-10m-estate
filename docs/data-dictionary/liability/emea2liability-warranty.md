# Emea2Liability Warranty

Finance reconciles the emea2liability warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2liability warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| liability ref | str | 10 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| line count | int | 5 |
| contact email | str | 80 |
| effective date | date | 8 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| quantity | int | 9 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
