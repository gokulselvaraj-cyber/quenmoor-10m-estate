# Iberia1Cargo Cancellation

Finance reconciles the iberia1cargo cancellation totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1cargo cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| priority | int | 3 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| created by | str | 12 |

Owner: Finance team.
