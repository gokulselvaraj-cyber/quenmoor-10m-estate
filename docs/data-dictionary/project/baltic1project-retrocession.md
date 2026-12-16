# Baltic1Project Retrocession

Every change to a baltic1project retrocession is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1project retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| project ref | str | 16 |
| container count | int | 5 |
| peril code | code | 4 |
| remarks | str | 120 |
| priority | int | 3 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
