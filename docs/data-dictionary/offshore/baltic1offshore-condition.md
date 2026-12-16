# Baltic1Offshore Condition

Finance reconciles the baltic1offshore condition totals against the ledger at the end of each period.
The baltic1offshore condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 16 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| status code | code | 3 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
