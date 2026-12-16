# Amer Project Voyage

Finance reconciles the amer project voyage totals against the ledger at the end of each period.
The nightly batch picks up open amer project voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| contact email | str | 80 |
| broker ref | str | 14 |
| status code | code | 3 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| country code | code | 2 |

Owner: Finance team.
