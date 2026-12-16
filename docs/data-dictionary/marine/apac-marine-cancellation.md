# Apac Marine Cancellation

Finance reconciles the apac marine cancellation totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac marine cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 12 |
| priority | int | 3 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| effective date | date | 8 |

Owner: Finance team.
