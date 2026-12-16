# Amer Marine Exposure

The nightly batch picks up open amer marine exposure records and carries them into the bordereau extract.
The amer marine exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 12 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| currency code | code | 3 |

Owner: Claims team.
