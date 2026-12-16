# Gulf1Cargo Ledger

The nightly batch picks up open gulf1cargo ledger records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1cargo ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 12 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| remarks | str | 120 |
| status code | code | 3 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Claims team.
