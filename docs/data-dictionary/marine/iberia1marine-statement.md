# Iberia1Marine Statement

The nightly batch picks up open iberia1marine statement records and carries them into the bordereau extract.
The iberia1marine statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 16 |
| port of loading | str | 5 |
| contact email | str | 80 |
| country code | code | 2 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Operations team.
