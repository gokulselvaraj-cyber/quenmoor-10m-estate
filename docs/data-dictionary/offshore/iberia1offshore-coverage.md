# Iberia1Offshore Coverage

Finance reconciles the iberia1offshore coverage totals against the ledger at the end of each period.
The iberia1offshore coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 10 |
| treaty ref | str | 12 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |

Owner: Reinsurance team.
