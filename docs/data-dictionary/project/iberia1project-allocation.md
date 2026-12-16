# Iberia1Project Allocation

The nightly batch picks up open iberia1project allocation records and carries them into the bordereau extract.
The iberia1project allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 16 |
| contact email | str | 80 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| status code | code | 3 |

Owner: Claims team.
