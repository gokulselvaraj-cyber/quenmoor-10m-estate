# Emea1Liability Settlement

Underwriting authority limits apply to the emea1liability settlement; amounts above the limit go to a referral queue.
The emea1liability settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 10 |
| net amount | dec | 15 |
| priority | int | 3 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| insured name | str | 60 |
| created ts | ts | 26 |

Owner: Underwriting team.
