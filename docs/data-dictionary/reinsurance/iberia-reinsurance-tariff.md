# Iberia Reinsurance Tariff

The nightly batch picks up open iberia reinsurance tariff records and carries them into the bordereau extract.
The nightly batch picks up open iberia reinsurance tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 16 |
| insured name | str | 60 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
