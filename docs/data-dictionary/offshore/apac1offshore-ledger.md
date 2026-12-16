# Apac1Offshore Ledger

The apac1offshore ledger is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1offshore ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 12 |
| sum insured | dec | 15 |
| priority | int | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| line count | int | 5 |
| approved flag | bool | 1 |
| container count | int | 5 |
| insured name | str | 60 |
| quantity | int | 9 |
| country code | code | 2 |

Owner: Reinsurance team.
