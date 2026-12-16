# Iberia Storage Invoice

Finance reconciles the iberia storage invoice totals against the ledger at the end of each period.
The iberia storage invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| effective date | date | 8 |
| remarks | str | 120 |
| port of loading | str | 5 |
| priority | int | 3 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| contact email | str | 80 |

Owner: Operations team.
