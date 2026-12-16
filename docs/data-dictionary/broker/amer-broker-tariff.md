# Amer Broker Tariff

The nightly batch picks up open amer broker tariff records and carries them into the bordereau extract.
The amer broker tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 16 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| line count | int | 5 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Finance team.
