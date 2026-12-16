# Nordic1Cargo Lineslip

Finance reconciles the nordic1cargo lineslip totals against the ledger at the end of each period.
The nightly batch picks up open nordic1cargo lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 16 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| effective date | date | 8 |
| created ts | ts | 26 |
| priority | int | 3 |
| port of loading | str | 5 |
| insured name | str | 60 |

Owner: Operations team.
