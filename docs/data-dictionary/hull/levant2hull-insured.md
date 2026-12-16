# Levant2Hull Insured

The levant2hull insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2hull insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 12 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| lien flag | bool | 1 |

Owner: Underwriting team.
