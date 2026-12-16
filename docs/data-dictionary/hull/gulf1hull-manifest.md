# Gulf1Hull Manifest

Underwriting authority limits apply to the gulf1hull manifest; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1hull manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 16 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Operations team.
