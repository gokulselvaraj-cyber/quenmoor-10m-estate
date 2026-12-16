# Emea2Liability Ledger

The nightly batch picks up open emea2liability ledger records and carries them into the bordereau extract.
The emea2liability ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 12 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| lien flag | bool | 1 |

Owner: Underwriting team.
