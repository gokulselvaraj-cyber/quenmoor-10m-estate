# Liability Invoice

The nightly batch picks up open liability invoice records and carries them into the bordereau extract.
The liability invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 16 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| container count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Operations team.
