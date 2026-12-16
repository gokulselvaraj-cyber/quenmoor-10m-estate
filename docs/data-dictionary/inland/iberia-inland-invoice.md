# Iberia Inland Invoice

The nightly batch picks up open iberia inland invoice records and carries them into the bordereau extract.
Finance reconciles the iberia inland invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 12 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| currency code | code | 3 |

Owner: Underwriting team.
