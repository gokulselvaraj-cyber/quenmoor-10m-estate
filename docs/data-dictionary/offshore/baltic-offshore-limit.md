# Baltic Offshore Limit

Finance reconciles the baltic offshore limit totals against the ledger at the end of each period.
Every change to a baltic offshore limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| offshore ref | str | 12 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |
| quantity | int | 9 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| insured name | str | 60 |

Owner: Operations team.
