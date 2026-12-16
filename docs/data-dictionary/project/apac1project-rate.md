# Apac1Project Rate

The nightly batch picks up open apac1project rate records and carries them into the bordereau extract.
Finance reconciles the apac1project rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 10 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| currency code | code | 3 |
| container count | int | 5 |

Owner: Finance team.
