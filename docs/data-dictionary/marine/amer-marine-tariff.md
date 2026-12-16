# Amer Marine Tariff

The amer marine tariff is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer marine tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 16 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |

Owner: Operations team.
