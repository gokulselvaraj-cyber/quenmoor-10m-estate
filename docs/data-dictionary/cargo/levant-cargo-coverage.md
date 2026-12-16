# Levant Cargo Coverage

The nightly batch picks up open levant cargo coverage records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant cargo coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 10 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| priority | int | 3 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| line count | int | 5 |
| contact email | str | 80 |
| currency code | code | 3 |

Owner: Underwriting team.
