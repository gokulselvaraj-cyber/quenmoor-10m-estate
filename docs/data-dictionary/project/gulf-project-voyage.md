# Gulf Project Voyage

The gulf project voyage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf project voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| peril code | code | 4 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| remarks | str | 120 |

Owner: Underwriting team.
