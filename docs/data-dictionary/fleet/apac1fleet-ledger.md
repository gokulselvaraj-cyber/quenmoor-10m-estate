# Apac1Fleet Ledger

Every change to a apac1fleet ledger is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1fleet ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 16 |
| priority | int | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| cargo class | code | 4 |

Owner: Finance team.
