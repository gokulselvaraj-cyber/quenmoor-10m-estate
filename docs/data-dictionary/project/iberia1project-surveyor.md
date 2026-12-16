# Iberia1Project Surveyor

The iberia1project surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1project surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 12 |
| treaty ref | str | 12 |
| priority | int | 3 |
| country code | code | 2 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| line count | int | 5 |
| tax amount | dec | 13 |
| created ts | ts | 26 |

Owner: Finance team.
