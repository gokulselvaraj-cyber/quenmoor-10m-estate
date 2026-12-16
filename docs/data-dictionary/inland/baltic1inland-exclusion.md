# Baltic1Inland Exclusion

Finance reconciles the baltic1inland exclusion totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1inland exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 16 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |

Owner: Finance team.
