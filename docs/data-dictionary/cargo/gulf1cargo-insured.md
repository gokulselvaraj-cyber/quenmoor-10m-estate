# Gulf1Cargo Insured

Underwriting authority limits apply to the gulf1cargo insured; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1cargo insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 12 |
| created by | str | 12 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| gross amount | dec | 15 |

Owner: Claims team.
