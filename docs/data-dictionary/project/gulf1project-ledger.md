# Gulf1Project Ledger

Every change to a gulf1project ledger is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1project ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 12 |
| line count | int | 5 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| expiry date | date | 8 |
| quantity | int | 9 |
| created ts | ts | 26 |
| priority | int | 3 |

Owner: Reinsurance team.
