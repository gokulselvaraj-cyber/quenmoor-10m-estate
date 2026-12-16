# Emea1Fleet Incident

Finance reconciles the emea1fleet incident totals against the ledger at the end of each period.
The nightly batch picks up open emea1fleet incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 10 |
| line count | int | 5 |
| treaty ref | str | 12 |
| priority | int | 3 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| surveyor ref | str | 12 |

Owner: Finance team.
