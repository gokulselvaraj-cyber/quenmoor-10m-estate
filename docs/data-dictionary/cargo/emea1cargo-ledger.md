# Emea1Cargo Ledger

The nightly batch picks up open emea1cargo ledger records and carries them into the bordereau extract.
The emea1cargo ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 12 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| country code | code | 2 |
| currency code | code | 3 |
| cargo class | code | 4 |
| container count | int | 5 |

Owner: Reinsurance team.
