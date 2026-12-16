# Emea2Reinsurance Document

Finance reconciles the emea2reinsurance document totals against the ledger at the end of each period.
Every change to a emea2reinsurance document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 10 |
| priority | int | 3 |
| sum insured | dec | 15 |
| created by | str | 12 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Underwriting team.
