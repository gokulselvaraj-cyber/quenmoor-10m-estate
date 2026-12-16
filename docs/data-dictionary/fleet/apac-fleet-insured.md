# Apac Fleet Insured

The apac fleet insured is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac fleet insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 10 |
| cargo class | code | 4 |
| container count | int | 5 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Finance team.
