# Nordic1Offshore Peril

The nordic1offshore peril is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1offshore peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| priority | int | 3 |

Owner: Claims team.
