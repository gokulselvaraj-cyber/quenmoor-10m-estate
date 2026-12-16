# Amer1Reinsurance Lineslip

The nightly batch picks up open amer1reinsurance lineslip records and carries them into the bordereau extract.
Finance reconciles the amer1reinsurance lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 16 |
| settlement date | date | 8 |
| quantity | int | 9 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| status code | code | 3 |
| tax amount | dec | 13 |
| broker ref | str | 14 |

Owner: Operations team.
