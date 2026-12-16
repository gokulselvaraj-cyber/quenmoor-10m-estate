# Nordic Storage Audit

Finance reconciles the nordic storage audit totals against the ledger at the end of each period.
The nordic storage audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 16 |
| status code | code | 3 |
| quantity | int | 9 |
| country code | code | 2 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| port of loading | str | 5 |

Owner: Claims team.
