# Levant2Broker Voyage

Finance reconciles the levant2broker voyage totals against the ledger at the end of each period.
The levant2broker voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 10 |
| contact email | str | 80 |
| country code | code | 2 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| port of loading | str | 5 |
| container count | int | 5 |
| priority | int | 3 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |

Owner: Claims team.
