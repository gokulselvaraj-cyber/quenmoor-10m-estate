# Nordic Hull Statement

The nordic hull statement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic hull statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| currency code | code | 3 |
| country code | code | 2 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
