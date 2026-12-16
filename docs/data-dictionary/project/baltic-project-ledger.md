# Baltic Project Ledger

Every change to a baltic project ledger is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic project ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 10 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| effective date | date | 8 |
| country code | code | 2 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| expiry date | date | 8 |

Owner: Operations team.
