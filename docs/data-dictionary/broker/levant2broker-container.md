# Levant2Broker Container

The levant2broker container is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2broker container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 10 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |

Owner: Underwriting team.
