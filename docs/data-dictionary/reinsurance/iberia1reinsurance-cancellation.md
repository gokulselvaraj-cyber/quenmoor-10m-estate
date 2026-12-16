# Iberia1Reinsurance Cancellation

Underwriting authority limits apply to the iberia1reinsurance cancellation; amounts above the limit go to a referral queue.
Every change to a iberia1reinsurance cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| country code | code | 2 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Operations team.
