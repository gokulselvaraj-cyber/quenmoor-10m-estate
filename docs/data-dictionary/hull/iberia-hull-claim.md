# Iberia Hull Claim

The nightly batch picks up open iberia hull claim records and carries them into the bordereau extract.
Finance reconciles the iberia hull claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| hull ref | str | 10 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| country code | code | 2 |
| expiry date | date | 8 |
| status code | code | 3 |
| cargo class | code | 4 |

Owner: Finance team.
