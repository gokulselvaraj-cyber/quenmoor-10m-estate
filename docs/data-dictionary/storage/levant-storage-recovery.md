# Levant Storage Recovery

The levant storage recovery is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant storage recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 10 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| cargo class | code | 4 |
| country code | code | 2 |
| vessel name | str | 40 |
| status code | code | 3 |

Owner: Finance team.
