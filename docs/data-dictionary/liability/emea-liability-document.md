# Emea Liability Document

The nightly batch picks up open emea liability document records and carries them into the bordereau extract.
The emea liability document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 12 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| country code | code | 2 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| status code | code | 3 |

Owner: Underwriting team.
