# Inland Slip

The inland slip is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the inland slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 10 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Finance team.
