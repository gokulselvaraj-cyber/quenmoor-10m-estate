# Apac Transit Incident

The nightly batch picks up open apac transit incident records and carries them into the bordereau extract.
Finance reconciles the apac transit incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 16 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| quantity | int | 9 |

Owner: Finance team.
