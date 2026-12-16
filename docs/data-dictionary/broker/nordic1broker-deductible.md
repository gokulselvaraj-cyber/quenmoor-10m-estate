# Nordic1Broker Deductible

The nightly batch picks up open nordic1broker deductible records and carries them into the bordereau extract.
Finance reconciles the nordic1broker deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 10 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| insured name | str | 60 |

Owner: Operations team.
