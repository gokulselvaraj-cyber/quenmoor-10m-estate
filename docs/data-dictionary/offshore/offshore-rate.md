# Offshore Rate

The offshore rate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the offshore rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 12 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| effective date | date | 8 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| peril code | code | 4 |

Owner: Finance team.
