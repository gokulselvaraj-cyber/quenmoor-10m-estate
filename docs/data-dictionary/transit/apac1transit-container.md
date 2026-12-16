# Apac1Transit Container

Underwriting authority limits apply to the apac1transit container; amounts above the limit go to a referral queue.
The apac1transit container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 10 |
| country code | code | 2 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| status code | code | 3 |
| expiry date | date | 8 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Finance team.
