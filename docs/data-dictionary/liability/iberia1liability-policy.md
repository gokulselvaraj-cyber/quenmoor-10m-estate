# Iberia1Liability Policy

Finance reconciles the iberia1liability policy totals against the ledger at the end of each period.
The nightly batch picks up open iberia1liability policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 12 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| created by | str | 12 |
| contact email | str | 80 |

Owner: Finance team.
