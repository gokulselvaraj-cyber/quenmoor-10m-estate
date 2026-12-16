# Amer1Cargo Settlement

Finance reconciles the amer1cargo settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1cargo settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| priority | int | 3 |
| insured name | str | 60 |
| cargo class | code | 4 |
| quantity | int | 9 |
| status code | code | 3 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| remarks | str | 120 |

Owner: Underwriting team.
