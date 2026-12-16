# Levant Broker Renewal

Finance reconciles the levant broker renewal totals against the ledger at the end of each period.
The levant broker renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 12 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| status code | code | 3 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |

Owner: Operations team.
