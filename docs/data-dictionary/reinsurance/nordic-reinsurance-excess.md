# Nordic Reinsurance Excess

Finance reconciles the nordic reinsurance excess totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic reinsurance excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 12 |
| created by | str | 12 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| container count | int | 5 |
| treaty ref | str | 12 |

Owner: Finance team.
