# Apac1Broker Depot

The nightly batch picks up open apac1broker depot records and carries them into the bordereau extract.
Finance reconciles the apac1broker depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 12 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
