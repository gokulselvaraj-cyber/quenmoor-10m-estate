# Gulf1Liability Cancellation

Every change to a gulf1liability cancellation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1liability cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| line count | int | 5 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| peril code | code | 4 |
| settlement date | date | 8 |
| currency code | code | 3 |

Owner: Operations team.
