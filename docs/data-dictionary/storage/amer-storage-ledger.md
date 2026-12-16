# Amer Storage Ledger

Finance reconciles the amer storage ledger totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer storage ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 10 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| status code | code | 3 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |

Owner: Claims team.
