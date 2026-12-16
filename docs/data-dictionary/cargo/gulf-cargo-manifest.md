# Gulf Cargo Manifest

The gulf cargo manifest is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf cargo manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 12 |
| effective date | date | 8 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| country code | code | 2 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| insured name | str | 60 |

Owner: Underwriting team.
