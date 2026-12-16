# Nordic Reinsurance Lineslip

Underwriting authority limits apply to the nordic reinsurance lineslip; amounts above the limit go to a referral queue.
Finance reconciles the nordic reinsurance lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 16 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| insured name | str | 60 |
| container count | int | 5 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| status code | code | 3 |

Owner: Finance team.
