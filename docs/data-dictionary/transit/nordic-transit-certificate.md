# Nordic Transit Certificate

Underwriting authority limits apply to the nordic transit certificate; amounts above the limit go to a referral queue.
The nordic transit certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 12 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| cargo class | code | 4 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| contact email | str | 80 |
| insured name | str | 60 |
| country code | code | 2 |

Owner: Claims team.
