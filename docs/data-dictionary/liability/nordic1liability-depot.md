# Nordic1Liability Depot

Finance reconciles the nordic1liability depot totals against the ledger at the end of each period.
The nordic1liability depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 12 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| contact email | str | 80 |
| quantity | int | 9 |

Owner: Underwriting team.
