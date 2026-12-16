# Apac Storage Endorsement

Underwriting authority limits apply to the apac storage endorsement; amounts above the limit go to a referral queue.
Finance reconciles the apac storage endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 10 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| status code | code | 3 |
| contact email | str | 80 |
| broker ref | str | 14 |
| currency code | code | 3 |

Owner: Finance team.
