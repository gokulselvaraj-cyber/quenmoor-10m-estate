# Levant2Marine Payment

Underwriting authority limits apply to the levant2marine payment; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2marine payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 16 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| cargo class | code | 4 |
| port of discharge | str | 5 |

Owner: Underwriting team.
