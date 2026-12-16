# Baltic1Reinsurance Settlement

Finance reconciles the baltic1reinsurance settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1reinsurance settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 10 |
| lien flag | bool | 1 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| effective date | date | 8 |

Owner: Finance team.
