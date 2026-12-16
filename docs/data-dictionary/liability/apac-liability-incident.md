# Apac Liability Incident

Finance reconciles the apac liability incident totals against the ledger at the end of each period.
The nightly batch picks up open apac liability incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| liability ref | str | 12 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| peril code | code | 4 |
| net amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| line count | int | 5 |
| effective date | date | 8 |

Owner: Finance team.
