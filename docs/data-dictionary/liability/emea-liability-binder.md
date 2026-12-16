# Emea Liability Binder

Underwriting authority limits apply to the emea liability binder; amounts above the limit go to a referral queue.
The emea liability binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 16 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Finance team.
