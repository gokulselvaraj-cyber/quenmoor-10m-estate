# Nordic Offshore Policy

Underwriting authority limits apply to the nordic offshore policy; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic offshore policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 16 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| remarks | str | 120 |
| cargo class | code | 4 |
| currency code | code | 3 |
| expiry date | date | 8 |
| quantity | int | 9 |
| broker ref | str | 14 |
| sum insured | dec | 15 |

Owner: Operations team.
