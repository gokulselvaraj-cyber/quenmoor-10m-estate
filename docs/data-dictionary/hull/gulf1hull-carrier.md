# Gulf1Hull Carrier

The nightly batch picks up open gulf1hull carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1hull carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 16 |
| priority | int | 3 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| line count | int | 5 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| insured name | str | 60 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
