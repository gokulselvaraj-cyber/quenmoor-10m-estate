# Iberia1Inland Slip

Finance reconciles the iberia1inland slip totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1inland slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 10 |
| net amount | dec | 15 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| status code | code | 3 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |

Owner: Finance team.
