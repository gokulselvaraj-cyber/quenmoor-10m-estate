# Baltic Broker Endorsement

Finance reconciles the baltic broker endorsement totals against the ledger at the end of each period.
Every change to a baltic broker endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 16 |
| expiry date | date | 8 |
| container count | int | 5 |
| port of discharge | str | 5 |
| created by | str | 12 |
| updated ts | ts | 26 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |

Owner: Operations team.
