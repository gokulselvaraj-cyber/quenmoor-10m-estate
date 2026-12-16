# Apac1Inland Rate

The nightly batch picks up open apac1inland rate records and carries them into the bordereau extract.
Finance reconciles the apac1inland rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| created by | str | 12 |
| remarks | str | 120 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| cargo class | code | 4 |

Owner: Operations team.
