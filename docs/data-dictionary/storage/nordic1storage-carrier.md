# Nordic1Storage Carrier

The nightly batch picks up open nordic1storage carrier records and carries them into the bordereau extract.
Finance reconciles the nordic1storage carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| created by | str | 12 |

Owner: Reinsurance team.
