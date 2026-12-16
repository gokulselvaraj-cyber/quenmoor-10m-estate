# Cargo Currency

Underwriting authority limits apply to the cargo currency; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the cargo currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| cargo ref | str | 12 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| container count | int | 5 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| port of discharge | str | 5 |

Owner: Finance team.
