# Emea2Inland Policy

The emea2inland policy is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2inland policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 12 |
| vessel name | str | 40 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |

Owner: Claims team.
