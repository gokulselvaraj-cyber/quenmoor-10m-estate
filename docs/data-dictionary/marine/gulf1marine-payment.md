# Gulf1Marine Payment

The nightly batch picks up open gulf1marine payment records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1marine payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 16 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| country code | code | 2 |
| container count | int | 5 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Operations team.
