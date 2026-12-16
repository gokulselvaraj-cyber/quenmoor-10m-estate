# Gulf1Hull Hold

Finance reconciles the gulf1hull hold totals against the ledger at the end of each period.
The gulf1hull hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 16 |
| peril code | code | 4 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| container count | int | 5 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| port of loading | str | 5 |
| priority | int | 3 |

Owner: Claims team.
