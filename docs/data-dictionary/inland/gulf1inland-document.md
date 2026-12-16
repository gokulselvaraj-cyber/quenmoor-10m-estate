# Gulf1Inland Document

The gulf1inland document is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1inland document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 16 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| line count | int | 5 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| created ts | ts | 26 |
| cargo class | code | 4 |

Owner: Operations team.
