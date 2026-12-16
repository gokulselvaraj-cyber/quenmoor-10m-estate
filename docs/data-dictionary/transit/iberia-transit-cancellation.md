# Iberia Transit Cancellation

Finance reconciles the iberia transit cancellation totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia transit cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 16 |
| cargo class | code | 4 |
| currency code | code | 3 |
| contact email | str | 80 |
| insured name | str | 60 |
| status code | code | 3 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| quantity | int | 9 |
| peril code | code | 4 |

Owner: Claims team.
