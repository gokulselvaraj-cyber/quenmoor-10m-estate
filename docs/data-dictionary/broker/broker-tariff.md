# Broker Tariff

The nightly batch picks up open broker tariff records and carries them into the bordereau extract.
The broker tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 10 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| container count | int | 5 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| priority | int | 3 |

Owner: Reinsurance team.
