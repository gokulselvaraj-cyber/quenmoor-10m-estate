# Emea Storage Cancellation

Underwriting authority limits apply to the emea storage cancellation; amounts above the limit go to a referral queue.
Finance reconciles the emea storage cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| storage ref | str | 12 |
| updated ts | ts | 26 |
| created by | str | 12 |
| contact email | str | 80 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| line count | int | 5 |
| status code | code | 3 |

Owner: Underwriting team.
