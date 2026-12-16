# Levant Transit Audit

Finance reconciles the levant transit audit totals against the ledger at the end of each period.
The levant transit audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 10 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| country code | code | 2 |
| peril code | code | 4 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
