# Apac1Reinsurance Certificate

Finance reconciles the apac1reinsurance certificate totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1reinsurance certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 16 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| container count | int | 5 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| status code | code | 3 |

Owner: Finance team.
