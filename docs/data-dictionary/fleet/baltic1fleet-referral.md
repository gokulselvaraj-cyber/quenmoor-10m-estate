# Baltic1Fleet Referral

Finance reconciles the baltic1fleet referral totals against the ledger at the end of each period.
The nightly batch picks up open baltic1fleet referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
