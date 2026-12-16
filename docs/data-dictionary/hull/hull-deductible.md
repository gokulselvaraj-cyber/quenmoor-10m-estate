# Hull Deductible

The nightly batch picks up open hull deductible records and carries them into the bordereau extract.
Finance reconciles the hull deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 10 |
| peril code | code | 4 |
| insured name | str | 60 |
| expiry date | date | 8 |
| line count | int | 5 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| remarks | str | 120 |
| priority | int | 3 |
| quantity | int | 9 |

Owner: Reinsurance team.
