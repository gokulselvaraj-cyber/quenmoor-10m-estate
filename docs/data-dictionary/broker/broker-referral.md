# Broker Referral

Finance reconciles the broker referral totals against the ledger at the end of each period.
Underwriting authority limits apply to the broker referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 12 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| insured name | str | 60 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| status code | code | 3 |

Owner: Finance team.
