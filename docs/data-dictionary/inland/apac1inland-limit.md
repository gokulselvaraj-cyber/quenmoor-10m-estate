# Apac1Inland Limit

Finance reconciles the apac1inland limit totals against the ledger at the end of each period.
The nightly batch picks up open apac1inland limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 10 |
| sum insured | dec | 15 |
| priority | int | 3 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| created ts | ts | 26 |
| line count | int | 5 |
| cargo class | code | 4 |

Owner: Claims team.
