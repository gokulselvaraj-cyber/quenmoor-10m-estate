# Nordic1Project Inspection

The nightly batch picks up open nordic1project inspection records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1project inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 12 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| cargo class | code | 4 |
| created by | str | 12 |
| tax amount | dec | 13 |

Owner: Claims team.
