# Apac1Cargo Insured

The nightly batch picks up open apac1cargo insured records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1cargo insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 10 |
| treaty ref | str | 12 |
| container count | int | 5 |
| country code | code | 2 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Claims team.
