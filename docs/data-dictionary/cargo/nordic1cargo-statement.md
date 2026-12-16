# Nordic1Cargo Statement

Finance reconciles the nordic1cargo statement totals against the ledger at the end of each period.
The nordic1cargo statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 12 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| settlement date | date | 8 |

Owner: Claims team.
