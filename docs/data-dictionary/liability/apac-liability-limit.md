# Apac Liability Limit

Finance reconciles the apac liability limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac liability limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| liability ref | str | 16 |
| remarks | str | 120 |
| currency code | code | 3 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| country code | code | 2 |
| cargo class | code | 4 |

Owner: Reinsurance team.
