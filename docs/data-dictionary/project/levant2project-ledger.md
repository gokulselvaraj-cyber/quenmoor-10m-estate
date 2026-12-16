# Levant2Project Ledger

The nightly batch picks up open levant2project ledger records and carries them into the bordereau extract.
Every change to a levant2project ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 12 |
| peril code | code | 4 |
| line count | int | 5 |
| quantity | int | 9 |
| created by | str | 12 |
| container count | int | 5 |
| effective date | date | 8 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |

Owner: Operations team.
