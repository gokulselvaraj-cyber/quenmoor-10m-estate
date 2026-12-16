# Apac Cargo Tariff

Finance reconciles the apac cargo tariff totals against the ledger at the end of each period.
The nightly batch picks up open apac cargo tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 16 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| status code | code | 3 |
| line count | int | 5 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| effective date | date | 8 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| created by | str | 12 |

Owner: Operations team.
