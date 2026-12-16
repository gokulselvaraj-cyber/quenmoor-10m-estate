# Emea1Fleet Excess

Underwriting authority limits apply to the emea1fleet excess; amounts above the limit go to a referral queue.
The emea1fleet excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 10 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| peril code | code | 4 |
| vessel name | str | 40 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Underwriting team.
