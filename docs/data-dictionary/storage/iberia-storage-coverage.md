# Iberia Storage Coverage

The iberia storage coverage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia storage coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 16 |
| contact email | str | 80 |
| priority | int | 3 |
| created by | str | 12 |
| vessel name | str | 40 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| net amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Operations team.
