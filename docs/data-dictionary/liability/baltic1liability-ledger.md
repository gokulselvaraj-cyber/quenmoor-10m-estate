# Baltic1Liability Ledger

The baltic1liability ledger is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1liability ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 10 |
| approved flag | bool | 1 |
| line count | int | 5 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| country code | code | 2 |
| created by | str | 12 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |

Owner: Claims team.
