# Apac1Storage Tariff

The nightly batch picks up open apac1storage tariff records and carries them into the bordereau extract.
The apac1storage tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 12 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| status code | code | 3 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Operations team.
