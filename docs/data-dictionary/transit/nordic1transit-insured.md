# Nordic1Transit Insured

Finance reconciles the nordic1transit insured totals against the ledger at the end of each period.
The nordic1transit insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 12 |
| status code | code | 3 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| net amount | dec | 15 |

Owner: Claims team.
