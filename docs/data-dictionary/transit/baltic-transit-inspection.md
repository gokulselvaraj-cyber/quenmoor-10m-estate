# Baltic Transit Inspection

Finance reconciles the baltic transit inspection totals against the ledger at the end of each period.
The baltic transit inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| transit ref | str | 12 |
| port of discharge | str | 5 |
| country code | code | 2 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| quantity | int | 9 |
| container count | int | 5 |
| peril code | code | 4 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
