# Gulf1Offshore Allocation

Every change to a gulf1offshore allocation is written to the audit table with the user id and a timestamp.
Every change to a gulf1offshore allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 10 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| cargo class | code | 4 |
| contact email | str | 80 |

Owner: Finance team.
