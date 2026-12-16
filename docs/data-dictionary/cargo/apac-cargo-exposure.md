# Apac Cargo Exposure

The nightly batch picks up open apac cargo exposure records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac cargo exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 10 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.
