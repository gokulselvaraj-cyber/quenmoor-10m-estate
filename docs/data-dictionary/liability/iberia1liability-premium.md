# Iberia1Liability Premium

Underwriting authority limits apply to the iberia1liability premium; amounts above the limit go to a referral queue.
Finance reconciles the iberia1liability premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| liability ref | str | 12 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| priority | int | 3 |

Owner: Finance team.
