# Nordic1Transit Currency

Underwriting authority limits apply to the nordic1transit currency; amounts above the limit go to a referral queue.
Finance reconciles the nordic1transit currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 16 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| created ts | ts | 26 |

Owner: Finance team.
