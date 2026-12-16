# Apac Broker Claim

Underwriting authority limits apply to the apac broker claim; amounts above the limit go to a referral queue.
Finance reconciles the apac broker claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 10 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| contact email | str | 80 |
| created by | str | 12 |
| port of loading | str | 5 |

Owner: Operations team.
