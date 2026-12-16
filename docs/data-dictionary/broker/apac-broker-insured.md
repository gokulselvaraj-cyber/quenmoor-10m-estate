# Apac Broker Insured

Finance reconciles the apac broker insured totals against the ledger at the end of each period.
The nightly batch picks up open apac broker insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 10 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| remarks | str | 120 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| voyage ref | str | 16 |

Owner: Finance team.
