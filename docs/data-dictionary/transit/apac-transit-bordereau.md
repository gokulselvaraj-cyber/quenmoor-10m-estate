# Apac Transit Bordereau

Underwriting authority limits apply to the apac transit bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open apac transit bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 12 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| settlement date | date | 8 |
| priority | int | 3 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| treaty ref | str | 12 |

Owner: Underwriting team.
