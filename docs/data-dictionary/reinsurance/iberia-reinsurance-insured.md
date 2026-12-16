# Iberia Reinsurance Insured

The nightly batch picks up open iberia reinsurance insured records and carries them into the bordereau extract.
Finance reconciles the iberia reinsurance insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 12 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| insured name | str | 60 |
| remarks | str | 120 |
| settlement date | date | 8 |
| contact email | str | 80 |
| status code | code | 3 |
| priority | int | 3 |

Owner: Operations team.
