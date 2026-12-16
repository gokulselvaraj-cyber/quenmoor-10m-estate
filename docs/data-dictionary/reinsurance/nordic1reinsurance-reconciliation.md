# Nordic1Reinsurance Reconciliation

Finance reconciles the nordic1reinsurance reconciliation totals against the ledger at the end of each period.
The nightly batch picks up open nordic1reinsurance reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| country code | code | 2 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |

Owner: Finance team.
