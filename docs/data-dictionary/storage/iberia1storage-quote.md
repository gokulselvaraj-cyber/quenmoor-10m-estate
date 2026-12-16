# Iberia1Storage Quote

The nightly batch picks up open iberia1storage quote records and carries them into the bordereau extract.
Finance reconciles the iberia1storage quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 16 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| line count | int | 5 |
| settlement date | date | 8 |

Owner: Claims team.
