# Levant Liability Settlement

Underwriting authority limits apply to the levant liability settlement; amounts above the limit go to a referral queue.
Finance reconciles the levant liability settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 12 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| created ts | ts | 26 |
| quantity | int | 9 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| line count | int | 5 |
| broker ref | str | 14 |
| updated ts | ts | 26 |

Owner: Underwriting team.
