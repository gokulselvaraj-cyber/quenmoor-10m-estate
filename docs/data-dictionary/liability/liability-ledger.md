# Liability Ledger

The liability ledger is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open liability ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 16 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| country code | code | 2 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| tax amount | dec | 13 |

Owner: Underwriting team.
