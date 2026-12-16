# Nordic Fleet Incident

The nightly batch picks up open nordic fleet incident records and carries them into the bordereau extract.
Finance reconciles the nordic fleet incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 12 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| effective date | date | 8 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| created ts | ts | 26 |

Owner: Finance team.
