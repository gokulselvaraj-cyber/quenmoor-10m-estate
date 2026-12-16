# Nordic Inland Bordereau

Finance reconciles the nordic inland bordereau totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic inland bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| inland ref | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |
| updated ts | ts | 26 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| cargo class | code | 4 |

Owner: Reinsurance team.
