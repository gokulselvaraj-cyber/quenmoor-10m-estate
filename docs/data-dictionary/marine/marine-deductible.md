# Marine Deductible

Underwriting authority limits apply to the marine deductible; amounts above the limit go to a referral queue.
The marine deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 12 |
| created by | str | 12 |
| created ts | ts | 26 |
| line count | int | 5 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| priority | int | 3 |

Owner: Operations team.
