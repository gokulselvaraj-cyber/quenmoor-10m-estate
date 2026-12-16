# Gulf1Cargo Document

Underwriting authority limits apply to the gulf1cargo document; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1cargo document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 16 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| contact email | str | 80 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| currency code | code | 3 |
| voyage ref | str | 16 |

Owner: Underwriting team.
