# Gulf Inland Bordereau

Underwriting authority limits apply to the gulf inland bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf inland bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| inland ref | str | 16 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| container count | int | 5 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| line count | int | 5 |
| reserve amount | dec | 15 |

Owner: Operations team.
