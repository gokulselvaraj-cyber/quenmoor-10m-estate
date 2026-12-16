# Gulf1Project Referral

The nightly batch picks up open gulf1project referral records and carries them into the bordereau extract.
Finance reconciles the gulf1project referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| project ref | str | 12 |
| line count | int | 5 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| peril code | code | 4 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
