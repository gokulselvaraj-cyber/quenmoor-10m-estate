# Levant Inland Recovery

The nightly batch picks up open levant inland recovery records and carries them into the bordereau extract.
Finance reconciles the levant inland recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| inland ref | str | 10 |
| priority | int | 3 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| settlement date | date | 8 |

Owner: Reinsurance team.
