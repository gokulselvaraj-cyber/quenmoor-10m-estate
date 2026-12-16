# Nordic1Storage Exposure

Finance reconciles the nordic1storage exposure totals against the ledger at the end of each period.
Every change to a nordic1storage exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 10 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| settlement date | date | 8 |

Owner: Claims team.
