# Liability Salvage

The nightly batch picks up open liability salvage records and carries them into the bordereau extract.
The liability salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| vessel name | str | 40 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| treaty ref | str | 12 |

Owner: Finance team.
