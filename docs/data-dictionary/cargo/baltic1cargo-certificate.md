# Baltic1Cargo Certificate

The baltic1cargo certificate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1cargo certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 12 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Claims team.
