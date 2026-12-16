# Emea Marine Exposure

The emea marine exposure is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea marine exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 10 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
