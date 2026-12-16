# Baltic Transit Premium

The baltic transit premium is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic transit premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 12 |
| contact email | str | 80 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| line count | int | 5 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| voyage ref | str | 16 |

Owner: Underwriting team.
