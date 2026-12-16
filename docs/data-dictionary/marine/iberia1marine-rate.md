# Iberia1Marine Rate

The nightly batch picks up open iberia1marine rate records and carries them into the bordereau extract.
Finance reconciles the iberia1marine rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 10 |
| cargo class | code | 4 |
| country code | code | 2 |
| remarks | str | 120 |
| insured name | str | 60 |
| peril code | code | 4 |
| settlement date | date | 8 |
| currency code | code | 3 |
| port of discharge | str | 5 |

Owner: Claims team.
