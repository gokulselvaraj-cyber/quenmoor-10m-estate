# Offshore Insured

The offshore insured is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the offshore insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 16 |
| sum insured | dec | 15 |
| container count | int | 5 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| effective date | date | 8 |
| created by | str | 12 |
| quantity | int | 9 |

Owner: Operations team.
