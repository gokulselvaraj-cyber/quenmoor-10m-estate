# Levant2Marine Treaty

The levant2marine treaty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2marine treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| marine ref | str | 16 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| line count | int | 5 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| contact email | str | 80 |

Owner: Operations team.
