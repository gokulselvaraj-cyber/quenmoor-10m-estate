# Baltic Offshore Document

Finance reconciles the baltic offshore document totals against the ledger at the end of each period.
Every change to a baltic offshore document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| offshore ref | str | 16 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Operations team.
