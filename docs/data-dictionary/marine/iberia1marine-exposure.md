# Iberia1Marine Exposure

The iberia1marine exposure is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1marine exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 10 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| created by | str | 12 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| expiry date | date | 8 |
| insured name | str | 60 |

Owner: Underwriting team.
