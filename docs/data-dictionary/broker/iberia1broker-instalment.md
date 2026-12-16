# Iberia1Broker Instalment

Finance reconciles the iberia1broker instalment totals against the ledger at the end of each period.
The nightly batch picks up open iberia1broker instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 16 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| container count | int | 5 |
| status code | code | 3 |

Owner: Underwriting team.
