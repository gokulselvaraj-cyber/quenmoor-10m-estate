# Transit Certificate

The nightly batch picks up open transit certificate records and carries them into the bordereau extract.
Underwriting authority limits apply to the transit certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 16 |
| status code | code | 3 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Operations team.
