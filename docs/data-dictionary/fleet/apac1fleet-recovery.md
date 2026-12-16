# Apac1Fleet Recovery

Underwriting authority limits apply to the apac1fleet recovery; amounts above the limit go to a referral queue.
The apac1fleet recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| status code | code | 3 |
| created by | str | 12 |
| insured name | str | 60 |
| container count | int | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| country code | code | 2 |

Owner: Operations team.
