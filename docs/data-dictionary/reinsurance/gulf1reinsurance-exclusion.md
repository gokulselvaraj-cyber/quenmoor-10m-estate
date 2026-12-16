# Gulf1Reinsurance Exclusion

The nightly batch picks up open gulf1reinsurance exclusion records and carries them into the bordereau extract.
Finance reconciles the gulf1reinsurance exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| created by | str | 12 |
| container count | int | 5 |
| peril code | code | 4 |
| insured name | str | 60 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Operations team.
