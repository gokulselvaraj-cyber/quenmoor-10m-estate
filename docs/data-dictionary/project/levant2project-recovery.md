# Levant2Project Recovery

Finance reconciles the levant2project recovery totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2project recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 12 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| rate pct | dec | 7 |
| country code | code | 2 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| insured name | str | 60 |

Owner: Reinsurance team.
