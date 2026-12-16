# Iberia1Fleet Insured

Underwriting authority limits apply to the iberia1fleet insured; amounts above the limit go to a referral queue.
The iberia1fleet insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 10 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |

Owner: Finance team.
