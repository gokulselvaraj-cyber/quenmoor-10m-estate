# Gulf1Inland Salvage

The gulf1inland salvage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1inland salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| priority | int | 3 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| line count | int | 5 |
| contact email | str | 80 |

Owner: Operations team.
