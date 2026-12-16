# Emea Fleet Tariff

The emea fleet tariff is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea fleet tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 16 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |

Owner: Finance team.
