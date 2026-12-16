# Baltic1Broker Exposure

Every change to a baltic1broker exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1broker exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 10 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| created ts | ts | 26 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Claims team.
