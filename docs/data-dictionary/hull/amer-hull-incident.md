# Amer Hull Incident

Finance reconciles the amer hull incident totals against the ledger at the end of each period.
The nightly batch picks up open amer hull incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 16 |
| status code | code | 3 |
| port of discharge | str | 5 |
| line count | int | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| country code | code | 2 |
| port of loading | str | 5 |

Owner: Finance team.
