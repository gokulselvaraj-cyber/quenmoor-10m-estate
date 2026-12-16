# Nordic Cargo Excess

Underwriting authority limits apply to the nordic cargo excess; amounts above the limit go to a referral queue.
The nordic cargo excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 10 |
| status code | code | 3 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| settlement date | date | 8 |
| created by | str | 12 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
