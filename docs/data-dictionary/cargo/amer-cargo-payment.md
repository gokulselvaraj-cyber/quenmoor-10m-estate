# Amer Cargo Payment

Underwriting authority limits apply to the amer cargo payment; amounts above the limit go to a referral queue.
Finance reconciles the amer cargo payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 16 |
| expiry date | date | 8 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| container count | int | 5 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| priority | int | 3 |

Owner: Operations team.
