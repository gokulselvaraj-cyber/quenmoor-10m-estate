# Iberia1Inland Incident

Finance reconciles the iberia1inland incident totals against the ledger at the end of each period.
The nightly batch picks up open iberia1inland incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 10 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| port of loading | str | 5 |

Owner: Operations team.
