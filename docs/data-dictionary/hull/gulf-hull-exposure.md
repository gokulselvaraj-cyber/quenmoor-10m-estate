# Gulf Hull Exposure

Every change to a gulf hull exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf hull exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 12 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Operations team.
