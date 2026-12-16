# Iberia Inland Manifest

Finance reconciles the iberia inland manifest totals against the ledger at the end of each period.
The nightly batch picks up open iberia inland manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 16 |
| gross amount | dec | 15 |
| container count | int | 5 |
| status code | code | 3 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| country code | code | 2 |

Owner: Operations team.
