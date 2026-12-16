# Baltic1Cargo Cancellation

Underwriting authority limits apply to the baltic1cargo cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1cargo cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 10 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| port of loading | str | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| expiry date | date | 8 |

Owner: Underwriting team.
