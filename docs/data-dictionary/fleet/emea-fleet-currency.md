# Emea Fleet Currency

The emea fleet currency is created when the broker binds cover and is closed once the final settlement is posted.
The emea fleet currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 12 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| insured name | str | 60 |

Owner: Underwriting team.
