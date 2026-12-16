# Baltic1Transit Settlement

Finance reconciles the baltic1transit settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1transit settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 10 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| peril code | code | 4 |

Owner: Reinsurance team.
