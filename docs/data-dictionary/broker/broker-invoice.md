# Broker Invoice

The broker invoice is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open broker invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 16 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| priority | int | 3 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Finance team.
