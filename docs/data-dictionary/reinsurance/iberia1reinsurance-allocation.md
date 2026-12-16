# Iberia1Reinsurance Allocation

Finance reconciles the iberia1reinsurance allocation totals against the ledger at the end of each period.
The nightly batch picks up open iberia1reinsurance allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 10 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| container count | int | 5 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |

Owner: Operations team.
