# Iberia1Fleet Coverage

Finance reconciles the iberia1fleet coverage totals against the ledger at the end of each period.
The nightly batch picks up open iberia1fleet coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 16 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Operations team.
