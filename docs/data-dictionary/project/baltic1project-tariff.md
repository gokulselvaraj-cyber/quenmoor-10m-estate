# Baltic1Project Tariff

The nightly batch picks up open baltic1project tariff records and carries them into the bordereau extract.
Finance reconciles the baltic1project tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 10 |
| created ts | ts | 26 |
| contact email | str | 80 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| peril code | code | 4 |

Owner: Claims team.
