# Nordic Hull Instalment

Finance reconciles the nordic hull instalment totals against the ledger at the end of each period.
The nordic hull instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 10 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| line count | int | 5 |
| priority | int | 3 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| country code | code | 2 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| container count | int | 5 |
| surveyor ref | str | 12 |

Owner: Claims team.
