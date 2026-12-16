# Baltic Project Tariff

Finance reconciles the baltic project tariff totals against the ledger at the end of each period.
The nightly batch picks up open baltic project tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 10 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| status code | code | 3 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| priority | int | 3 |
| tax amount | dec | 13 |
| created ts | ts | 26 |

Owner: Reinsurance team.
