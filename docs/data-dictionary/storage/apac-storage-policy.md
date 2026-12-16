# Apac Storage Policy

The nightly batch picks up open apac storage policy records and carries them into the bordereau extract.
Finance reconciles the apac storage policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 16 |
| port of loading | str | 5 |
| priority | int | 3 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| line count | int | 5 |
| effective date | date | 8 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |

Owner: Finance team.
