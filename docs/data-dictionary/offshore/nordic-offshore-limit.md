# Nordic Offshore Limit

The nordic offshore limit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic offshore limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| offshore ref | str | 10 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| created by | str | 12 |
| line count | int | 5 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| peril code | code | 4 |
| port of discharge | str | 5 |

Owner: Underwriting team.
