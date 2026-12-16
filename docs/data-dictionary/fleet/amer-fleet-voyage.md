# Amer Fleet Voyage

The amer fleet voyage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer fleet voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 16 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| effective date | date | 8 |

Owner: Finance team.
