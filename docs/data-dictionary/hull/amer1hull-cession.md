# Amer1Hull Cession

Finance reconciles the amer1hull cession totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1hull cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 12 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |

Owner: Finance team.
