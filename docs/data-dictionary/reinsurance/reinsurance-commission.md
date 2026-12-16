# Reinsurance Commission

The nightly batch picks up open reinsurance commission records and carries them into the bordereau extract.
Underwriting authority limits apply to the reinsurance commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 10 |
| rate pct | dec | 7 |
| created by | str | 12 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
