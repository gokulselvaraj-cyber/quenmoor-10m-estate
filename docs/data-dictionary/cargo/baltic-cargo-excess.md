# Baltic Cargo Excess

Finance reconciles the baltic cargo excess totals against the ledger at the end of each period.
Every change to a baltic cargo excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| peril code | code | 4 |
| contact email | str | 80 |
| container count | int | 5 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Claims team.
