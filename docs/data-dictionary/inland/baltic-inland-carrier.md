# Baltic Inland Carrier

Finance reconciles the baltic inland carrier totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic inland carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 12 |
| country code | code | 2 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| contact email | str | 80 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| line count | int | 5 |
| insured name | str | 60 |

Owner: Finance team.
