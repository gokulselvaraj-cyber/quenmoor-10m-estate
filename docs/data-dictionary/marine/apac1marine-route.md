# Apac1Marine Route

Underwriting authority limits apply to the apac1marine route; amounts above the limit go to a referral queue.
Finance reconciles the apac1marine route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| marine ref | str | 16 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| priority | int | 3 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
