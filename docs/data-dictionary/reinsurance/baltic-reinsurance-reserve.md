# Baltic Reinsurance Reserve

Every change to a baltic reinsurance reserve is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic reinsurance reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 10 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| priority | int | 3 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| broker ref | str | 14 |
| container count | int | 5 |

Owner: Claims team.
