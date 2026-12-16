# Amer1Reinsurance Commission

Finance reconciles the amer1reinsurance commission totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1reinsurance commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 16 |
| settlement date | date | 8 |
| remarks | str | 120 |
| line count | int | 5 |
| country code | code | 2 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| priority | int | 3 |
| container count | int | 5 |
| status code | code | 3 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| broker ref | str | 14 |

Owner: Finance team.
