# Iberia Project Settlement

The nightly batch picks up open iberia project settlement records and carries them into the bordereau extract.
Finance reconciles the iberia project settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 10 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| updated ts | ts | 26 |

Owner: Underwriting team.
