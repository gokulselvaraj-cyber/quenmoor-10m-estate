# Gulf Offshore Cancellation

The gulf offshore cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf offshore cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| offshore ref | str | 16 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| currency code | code | 3 |

Owner: Claims team.
