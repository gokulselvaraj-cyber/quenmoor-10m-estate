# Baltic Reinsurance Endorsement

The baltic reinsurance endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic reinsurance endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 10 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| line count | int | 5 |
| insured name | str | 60 |

Owner: Operations team.
