# Liability Claim

The liability claim is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the liability claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 10 |
| tax amount | dec | 13 |
| created by | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| country code | code | 2 |

Owner: Operations team.
