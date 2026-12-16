# Nordic1Offshore Tariff

The nightly batch picks up open nordic1offshore tariff records and carries them into the bordereau extract.
The nordic1offshore tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 16 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| line count | int | 5 |

Owner: Claims team.
