# Emea1Reinsurance Hold

The nightly batch picks up open emea1reinsurance hold records and carries them into the bordereau extract.
Finance reconciles the emea1reinsurance hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 10 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| status code | code | 3 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| container count | int | 5 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
