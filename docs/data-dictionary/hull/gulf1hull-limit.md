# Gulf1Hull Limit

Underwriting authority limits apply to the gulf1hull limit; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1hull limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 16 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| line count | int | 5 |
| status code | code | 3 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
