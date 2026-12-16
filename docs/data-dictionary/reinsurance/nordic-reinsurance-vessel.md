# Nordic Reinsurance Vessel

Finance reconciles the nordic reinsurance vessel totals against the ledger at the end of each period.
Every change to a nordic reinsurance vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| reinsurance ref | str | 16 |
| effective date | date | 8 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| country code | code | 2 |
| insured name | str | 60 |
| lien flag | bool | 1 |

Owner: Finance team.
