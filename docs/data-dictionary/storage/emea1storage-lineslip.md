# Emea1Storage Lineslip

Every change to a emea1storage lineslip is written to the audit table with the user id and a timestamp.
The emea1storage lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 16 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| priority | int | 3 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| contact email | str | 80 |

Owner: Underwriting team.
