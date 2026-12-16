# Baltic Fleet Excess

The nightly batch picks up open baltic fleet excess records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic fleet excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 16 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| line count | int | 5 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| quantity | int | 9 |

Owner: Finance team.
