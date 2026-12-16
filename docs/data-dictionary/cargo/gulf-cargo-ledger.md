# Gulf Cargo Ledger

Every change to a gulf cargo ledger is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf cargo ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 16 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |

Owner: Claims team.
