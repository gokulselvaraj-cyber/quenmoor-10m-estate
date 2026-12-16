# Levant2Storage Rate

The nightly batch picks up open levant2storage rate records and carries them into the bordereau extract.
Finance reconciles the levant2storage rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 10 |
| settlement date | date | 8 |
| line count | int | 5 |
| peril code | code | 4 |
| insured name | str | 60 |
| cargo class | code | 4 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Claims team.
