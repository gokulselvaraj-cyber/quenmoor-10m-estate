# Baltic1Broker Claim

The baltic1broker claim is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1broker claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 12 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| created ts | ts | 26 |

Owner: Claims team.
