# Apac Hull Port

The nightly batch picks up open apac hull port records and carries them into the bordereau extract.
Finance reconciles the apac hull port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 12 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| contact email | str | 80 |
| quantity | int | 9 |
| port of loading | str | 5 |

Owner: Reinsurance team.
