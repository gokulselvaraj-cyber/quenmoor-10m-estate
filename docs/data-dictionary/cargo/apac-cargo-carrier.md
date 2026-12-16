# Apac Cargo Carrier

The nightly batch picks up open apac cargo carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac cargo carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 10 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| currency code | code | 3 |
| cargo class | code | 4 |
| created by | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
