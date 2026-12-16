# Amer1Hull Incident

Finance reconciles the amer1hull incident totals against the ledger at the end of each period.
The nightly batch picks up open amer1hull incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 16 |
| container count | int | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| insured name | str | 60 |

Owner: Operations team.
