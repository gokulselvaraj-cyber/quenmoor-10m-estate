# Iberia1Transit Slip

The iberia1transit slip is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1transit slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| settlement date | date | 8 |
| quantity | int | 9 |
| peril code | code | 4 |
| currency code | code | 3 |
| lien flag | bool | 1 |

Owner: Operations team.
