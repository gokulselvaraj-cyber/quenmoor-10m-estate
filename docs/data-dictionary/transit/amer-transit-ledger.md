# Amer Transit Ledger

The nightly batch picks up open amer transit ledger records and carries them into the bordereau extract.
Every change to a amer transit ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 12 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| country code | code | 2 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| created by | str | 12 |
| container count | int | 5 |

Owner: Operations team.
