# Baltic Transit Excess

The baltic transit excess is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic transit excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 10 |
| lien flag | bool | 1 |
| line count | int | 5 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| contact email | str | 80 |

Owner: Claims team.
