# Apac Cargo Cession

Finance reconciles the apac cargo cession totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac cargo cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| cargo ref | str | 10 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| container count | int | 5 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Operations team.
