# Nordic Offshore Incident

Underwriting authority limits apply to the nordic offshore incident; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic offshore incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 10 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| country code | code | 2 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| currency code | code | 3 |

Owner: Claims team.
