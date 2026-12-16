# Nordic1Reinsurance Salvage

Every change to a nordic1reinsurance salvage is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1reinsurance salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 16 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Operations team.
