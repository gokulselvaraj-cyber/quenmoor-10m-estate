# Levant2Inland Limit

Underwriting authority limits apply to the levant2inland limit; amounts above the limit go to a referral queue.
The levant2inland limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 12 |
| priority | int | 3 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| contact email | str | 80 |

Owner: Finance team.
