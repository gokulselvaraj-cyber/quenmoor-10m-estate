# Nordic Storage Carrier

The nightly batch picks up open nordic storage carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic storage carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 10 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| line count | int | 5 |
| container count | int | 5 |
| broker ref | str | 14 |
| created by | str | 12 |

Owner: Reinsurance team.
