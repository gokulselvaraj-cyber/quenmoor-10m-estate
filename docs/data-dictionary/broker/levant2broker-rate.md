# Levant2Broker Rate

Finance reconciles the levant2broker rate totals against the ledger at the end of each period.
The nightly batch picks up open levant2broker rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 12 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| line count | int | 5 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |

Owner: Reinsurance team.
