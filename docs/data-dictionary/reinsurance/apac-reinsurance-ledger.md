# Apac Reinsurance Ledger

The apac reinsurance ledger is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac reinsurance ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 10 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| gross weight kg | dec | 11 |

Owner: Operations team.
