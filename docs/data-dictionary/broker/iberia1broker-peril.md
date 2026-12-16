# Iberia1Broker Peril

Finance reconciles the iberia1broker peril totals against the ledger at the end of each period.
The nightly batch picks up open iberia1broker peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 12 |
| line count | int | 5 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| quantity | int | 9 |
| country code | code | 2 |

Owner: Underwriting team.
