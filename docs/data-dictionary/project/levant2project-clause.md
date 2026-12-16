# Levant2Project Clause

Underwriting authority limits apply to the levant2project clause; amounts above the limit go to a referral queue.
The levant2project clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Finance team.
